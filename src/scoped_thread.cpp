#include <memory>
#include <iostream>
#include <chrono>
#include <thread>

struct main_handle_t {
	
};

struct sub_handle_t {
	
};

class EventHandler
{
	
	public:
		EventHandler(void)
		{
			std::cout << "Creating event handler" << std::endl;
		}

		void GetHandle(void)
		{

		}

		~EventHandler(void)
		{
			std::cout << "Destroying event handler" << std::endl;
		}

	private:

};

class ScopedThread
{
	private:
		std::thread _t;
		std::shared_ptr<bool> fStop;

	public:
		ScopedThread(std::thread t, std::shared_ptr<bool> s) : _t(std::move(t)), fStop(s)
		{
			std::cout << "Creating Scoped Thread" << std::endl;
			
		}


		~ScopedThread(void)
		{
			std::cout << "Destroying Scoped Thread" << std::endl;
			*fStop = true;
			_t.join();
		}
};

void thread_task(int time_ms, int task_num, std::shared_ptr<bool> fStop) // add stop pointer
{
	std::chrono::milliseconds time_span(time_ms);
	while(1)
	{
		std::cout << "Printing from thread task " << task_num << std::endl;
		std::this_thread::sleep_for(time_span);

		if(*fStop)
		{
			return;
		}
	}
}




int main(void)
{

	std::shared_ptr<bool> sp = std::make_shared<bool>(false);

	ScopedThread st_1(std::thread(thread_task, 1000, 1, sp), sp);

	{


		std::shared_ptr<bool> sp1 = std::make_shared<bool>(false);

		ScopedThread st_2(std::thread(thread_task, 2000, 2, sp1), sp1);

		std::cin.get();

	}

	std::cin.get();

	return 0;
}
