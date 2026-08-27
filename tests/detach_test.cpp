#include "process.hpp"

#include <chrono>
#include <iostream>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#else
#include <cerrno>
#include <csignal>
#endif

using namespace TinyProcessLib;

int main() {
#ifdef _WIN32
  Process process("cmd /C ping 127.0.0.1 -n 3 >NUL", "");
#else
  Process process("sleep 2", "");
#endif
  const Process::id_type process_id = process.get_id();
  if(process_id == 0) {
    std::cerr << "Process did not start." << std::endl;
    return 1;
  }
  if(!process.detach() || !process.is_detached()) {
    std::cerr << "Process did not detach." << std::endl;
    return 1;
  }

  std::this_thread::sleep_for(std::chrono::milliseconds(100));
#ifdef _WIN32
  HANDLE handle = OpenProcess(SYNCHRONIZE, FALSE, process_id);
  if(!handle) {
    std::cerr << "Detached process is unavailable." << std::endl;
    return 1;
  }
  const DWORD wait_result = WaitForSingleObject(handle, 0);
  CloseHandle(handle);
  if(wait_result != WAIT_TIMEOUT) {
    std::cerr << "Detached process exited too early." << std::endl;
    return 1;
  }
#else
  if(kill(process_id, 0) != 0 && errno != EPERM) {
    std::cerr << "Detached process is unavailable." << std::endl;
    return 1;
  }
#endif
  return 0;
}
