#include <cstdint>
#include <iostream>
#include <memory>
#include <queue>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>

#define GLOB_KILL 0xFF


class ScopedThread
{

	private:
		std::thread _t;

	public:
		ScopedThread(std::thread t) : _t(std::move(t)) 
		{
			std::cout << "Creating scoped thread" << std::endl;
		}

		~ScopedThread(void) 	
		{
			std::cout << "Destroying scoped thread" << std::endl;
			if(_t.joinable())
			{
				_t.join();
			}
		}
};

class EventHandler
{

	private:

		std::queue<uint8_t> mEventQueue; 
		void (*mLoopRef)(EventHandler *);
		std::mutex mMtx;

	public:
		EventHandler(void)
		{
			std::cout << "Creating Event Handler" << std::endl;
		}


		void RegisterEventLoop(void (*loop)(EventHandler *))
		{
			mLoopRef = loop;
		}

		void EventLoop(void)
		{
			mLoopRef(this);
		}

		std::queue<uint8_t>* GetQueue(void)
		{
			return &mEventQueue;
		}

		uint8_t GetAndPopQueue(void)
		{
			std::lock_guard<std::mutex> lock(mMtx);
			uint8_t tmp = mEventQueue.front();
			mEventQueue.pop();
			return tmp;
		}

		void PublishEvent(uint8_t event)
		{
			std::lock_guard<std::mutex> lock(mMtx);
			mEventQueue.push(event);
		}

		~EventHandler(void)
		{
			std::cout << "Destroying Event Handler" << std::endl;
		}

};


void DummyLoop(EventHandler *handle)
{

	typedef enum : uint8_t {
		EVENT_1,
		EVENT_2,
		EVENT_3,
	} DummyEvents;


	while(1)
	{

		if(!handle->GetQueue()->empty())
		{
			switch(handle->GetAndPopQueue())
			{
				case(EVENT_1):
					std::cout << "Executing event 1" << std::endl;
					break;
				case(EVENT_2):
					std::cout << "Executing event 2" << std::endl;
					break;
				case(EVENT_3):
					std::cout << "Executing event 3" << std::endl;
					break;
				case(GLOB_KILL):
					std::cout << "Destroying loop" << std::endl;
					return;
				default: 
					break;
			};

			
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(100));

	}

}
int main(void)
{

	std::shared_ptr<EventHandler> GlobEvent = std::make_shared<EventHandler>();

	GlobEvent->RegisterEventLoop(DummyLoop);

	ScopedThread st(std::thread(&EventHandler::EventLoop, GlobEvent));

	GlobEvent->PublishEvent(0);

	std::this_thread::sleep_for(std::chrono::milliseconds(1000));

	GlobEvent->PublishEvent(1);

	std::this_thread::sleep_for(std::chrono::milliseconds(2000));

	GlobEvent->PublishEvent(2);

	std::this_thread::sleep_for(std::chrono::milliseconds(3000));

	GlobEvent->PublishEvent(0xFF);

	std::cin.get();

	return 0;
}
