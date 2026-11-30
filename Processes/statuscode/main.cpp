#include <iostream>
#include <thread>
#include <unistd.h>
#include <vector>
#include <sys/wait.h>

// This program uses curl to download a file, then continues once the download is complete.
int main(int argc, char* argv[])
{
    std::cout << "Starting curl" << std::endl;
    // Download a file with curl, then do something with it.
    int cid {fork()};
    if (cid == 0) {
        std::cout << "Starting download..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(10));
        // Child process. Run curl.

        std::vector<std::string> progArgs {"/bin/curl", "curl", "-f", "-L", "-o", "demo.cpp", "htt..."};
        std::vector<char*> argBuffers{};
        for (size_t i {0}; i < progArgs.size(); ++i) {
            argBuffers.push_back(progArgs[i].data());
        }
        argBuffers.push_back(nullptr);
        execv(argBuffers[0], argBuffers.data());

        execl("/bin/curl",
            "curl",
            "-f",
            "-L",
            "-o",
            "demo.cpp",
            "https://drive.google.com/uc?export=download&id=17vxURsbI0ubvgERu9vejsaTkTooIOhC7284729jasdflja34289478S",
            static_cast<char*>(nullptr));
    }
    else {
        int statusCode;
        std::cout << "Waiting for download..." << std::endl;
        waitpid(cid, &statusCode, 0);
        if (statusCode == 0) {
            std::cout << "Download was a success" << std::endl;

            // Do something with the file here.


            return 0;
        }
        else {
            std::cout << "curl failed with code " << statusCode << std::endl;
            return 1;
        }
    }
}
