#include <chrono>
#include <iostream>
#include <string>
#include <thread>

int main() {
  std::string ip = "";
  short max_ping = 0;
  std::cout << "Enter server IP:" << std::endl;
  std::cin >> ip;
  std::cout << "Enter trigger ping (ms):" << std::endl;
  std::cin >> max_ping;
#ifdef _WIN32
  std::string cmd = "ping -n 1 " + ip + " > nul";
#else
  std::string cmd = "ping -c 1 " + ip + " > /dev/null 2>&1";
#endif

  std::cout << "Ping started..." << std::endl;
  while (true) {
    auto start = std::chrono::high_resolution_clock::now();
    std::system(cmd.c_str());
    auto end = std::chrono::high_resolution_clock::now();
    auto ping =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
            .count();
    if (ping > max_ping) {
      std::cout << "WARNING!!! Ping (ms): " << ping << std::endl;
    }

    std::this_thread::sleep_for(std::chrono::seconds(3));
  }
  return 0;
}
