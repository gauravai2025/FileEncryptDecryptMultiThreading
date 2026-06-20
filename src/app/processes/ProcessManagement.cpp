#include "processManagement.hpp"
#include "../encryptDecrypt/Cryption.hpp"

#include <iostream>

ProcessManagement::ProcessManagement(size_t numThreads)
    : stop(false)
{
    for (size_t i = 0; i < numThreads; i++)
    {
        workers.emplace_back(&ProcessManagement::executeTasks, this);
    }
}

bool ProcessManagement::submitToQueue(std::unique_ptr<Task> task)
{
    {
        std::unique_lock<std::mutex> lock(queueLock);

        notFull.wait(lock, [this]()
        {
            return taskQueue.size() < MAX_QUEUE_SIZE;
        });

        taskQueue.push(std::move(task));
    }

    notEmpty.notify_one();
    return true;
}

void ProcessManagement::executeTasks()
{
    while (true)
    {
        std::unique_ptr<Task> task;

        {
            std::unique_lock<std::mutex> lock(queueLock);

            notEmpty.wait(lock, [this]()
            {
                return stop || !taskQueue.empty();
            });

            if (stop && taskQueue.empty())
                return;

            task = std::move(taskQueue.front());
            taskQueue.pop();
        }

        notFull.notify_one();

        std::cout << "Thread "
                  << std::this_thread::get_id()
                  << " processing "
                  << task->filePath
                  << std::endl;

        executeCryption(*task);
    }
}

ProcessManagement::~ProcessManagement()
{
    {
        std::unique_lock<std::mutex> lock(queueLock);
        stop = true;
    }

    notEmpty.notify_all();

    for (auto& worker : workers)
    {
        if (worker.joinable())
            worker.join();
    }
}