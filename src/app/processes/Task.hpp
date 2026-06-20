#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include <fstream>

enum class Action
{
    ENCRYPT,
    DECRYPT
};

struct Task
{
    std::string filePath;
    std::fstream f_stream;
    Action action;

    Task(std::fstream&& stream,
         Action act,
         const std::string& path)
        : filePath(path),
          f_stream(std::move(stream)),
          action(act)
    {
    }

    // Move constructor
    Task(Task&&) = default;

    // Move assignment operator
    Task& operator=(Task&&) = default;

    // Disable copying because fstream cannot be copied
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
};

#endif