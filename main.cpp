#include <iostream>
#include <filesystem>

#include "./src/app/processes/processManagement.hpp"
#include "./src/app/processes/Task.hpp"
#include "./src/app/fileHandling/IO.hpp"

namespace fs = std::filesystem;

int main()
{
    std::string directory;
    std::string action;

    

    std::cout << "Enter file directory path: ";
    std::getline(std::cin, directory);

    std::cout << "Enter file action (encrypt/decrypt): ";
    std::getline(std::cin, action);

if (action != "encrypt" && action != "decrypt")
{
    std::cout << "Invalid action. Please enter encrypt or decrypt."
              << std::endl;
    return 1;
}

    try
    {
        if (fs::exists(directory) && fs::is_directory(directory))
        {
            // Create thread pool with 4 worker threads
            ProcessManagement processManagement(4);

            for (const auto& entry : fs::recursive_directory_iterator(directory))
            {
                if (entry.is_regular_file())
                {
                    std::string filePath = entry.path().string();

                    IO io(filePath);
                    std::fstream f_stream = std::move(io.getFileStream());

                    if (f_stream.is_open())
                    {
                        Action taskAction =
                            (action == "encrypt")
                                ? Action::ENCRYPT
                                : Action::DECRYPT;

                        auto task = std::make_unique<Task>(
                            std::move(f_stream),
                            taskAction,
                            filePath
                        );

                        processManagement.submitToQueue(std::move(task));
                    }
                    else
                    {
                        std::cout << "Unable to open file: "
                                  << filePath
                                  << std::endl;
                    }
                }
            }

            std::cout << "All tasks submitted successfully."
                      << std::endl;
        }
        else
        {
            std::cout << "Directory does not exist / invalid directory"
                      << std::endl;
        }
    }
    catch (const fs::filesystem_error& ex)
    {
        std::cout << "Filesystem error: "
                  << ex.what()
                  << std::endl;
    }
    catch (const std::exception& ex)
    {
        std::cout << "Error: "
                  << ex.what()
                  << std::endl;
    }

    return 0;
}