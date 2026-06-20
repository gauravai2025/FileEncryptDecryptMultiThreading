#ifndef PROCESS_MANAGEMENT_HPP
#define PROCESS_MANAGEMENT_HPP

#include <memory>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>

#include "Task.hpp"

class ProcessManagement
{
public:
    ProcessManagement(size_t numThreads = 4);
    ~ProcessManagement();

    bool submitToQueue(std::unique_ptr<Task> task);

private:
    void executeTasks();

    std::queue<std::unique_ptr<Task>> taskQueue;

    std::mutex queueLock;
    std::condition_variable notEmpty;
    std::condition_variable notFull;

    std::vector<std::thread> workers;

    bool stop;

    static constexpr int MAX_QUEUE_SIZE = 1000;
};

#endif