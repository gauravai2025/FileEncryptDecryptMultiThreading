#include "Cryption.hpp"
#include "../fileHandling/ReadEnv.cpp"

#include <ctime>
#include <iomanip>
#include <iostream>

int executeCryption(Task& task)
{
    try
    {
        ReadEnv env;
        std::string envkey = env.getenv();
        int key = std::stoi(envkey);

        if (task.action == Action::ENCRYPT)
        {
            char ch;

            while (task.f_stream.get(ch))
            {
                ch = (ch + key) % 256;

                task.f_stream.seekp(-1, std::ios::cur);
                task.f_stream.put(ch);
            }
        }
        else
        {
            char ch;

            while (task.f_stream.get(ch))
            {
                ch = (ch - key + 256) % 256;

                task.f_stream.seekp(-1, std::ios::cur);
                task.f_stream.put(ch);
            }
        }

        task.f_stream.close();

        std::time_t t = std::time(nullptr);

        std::tm now;
        localtime_r(&t, &now);

        std::cout << "Exiting the encryption/decryption at: "
                  << std::put_time(&now, "%Y-%m-%d %H:%M:%S")
                  << std::endl;

        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
}