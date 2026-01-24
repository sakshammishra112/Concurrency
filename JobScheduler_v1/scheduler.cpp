#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

enum class Priority {
    HIGH = 0, 
    MEDIUM = 1,
    LOW = 2
};

struct Job {
    int id;
    Priority priority;
    std::chrono::steady_clock::time_point created;
};

class JobScheduler {
private:
    std::queue<Job> queues[3];
    std::mutex mutexes[3];
    std::condition_variable cv;
    bool shutdown = false;
public:
    void submit(Job job) {
        int p = static_cast<int>(job.priority);
        {
            std::lock_guard<std::mutex> lock(mutexes[p]);
            queues[p].push(job);
        }
        cv.notify_one();
    }

    bool fetch(Job& job) {
        std::unique_lock<std::mutex> waitlock(mutexes[0], std::defer_lock);
        cv.wait(waitlock, [&]{
            return shutdown || hasJobs();
        });

        if( shutdown ) return false;

        for( int i=0; i<3; i++ ) {
            std::lock_guard<std::mutex> lock(mutexes[i]);
            if( !queues[i].empty() ) {
                job = queues[i].front();
                queues[i].pop();
                return true;
            }
        }
        return false;
    }

    void stop() {
        shutdown = true;
        cv.notify_all();
    }
private:
    bool hasJobs() {
        for( int i=0; i<3; i++ ) {
            std::lock_guard<std::mutex> lock(mutexes[i]);
            if( !queues[i].empty() ) {
                return true;
            }
        }
        return false;
    }
};

void worker(JobScheduler& scheduler, int workerId) {
    Job job;
    while( scheduler.fetch(job) ) {
        std::cout << "Worker " << workerId
                  << " executing job " << job.id
                  << " (priority " << static_cast<int>(job.priority) << ")\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

int main() {
    JobScheduler scheduler;

    std::thread w1(worker, std::ref(scheduler), 1);
    std::thread w2(worker, std::ref(scheduler), 2);

    scheduler.submit({1, Priority::LOW, std::chrono::steady_clock::now()});
    scheduler.submit({2, Priority::HIGH, std::chrono::steady_clock::now()});
    scheduler.submit({3, Priority::MEDIUM, std::chrono::steady_clock::now()});
    scheduler.submit({4, Priority::HIGH, std::chrono::steady_clock::now()});

    std::this_thread::sleep_for(std::chrono::seconds(3));
    scheduler.stop();

    w1.join();
    w2.join();
}
