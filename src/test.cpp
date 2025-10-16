#include <chrono>
#include <iostream>
#include <thread>

int main() {
  std::cout << "프로그램 시작 5초 후 종료 ..." << std::endl;
  std::this_thread::sleep_for(std::chrono::seconds(5));
  std::cout << "프로그램 종료" << std::endl;

  return 0;
}
