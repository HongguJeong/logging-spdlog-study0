#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/spdlog.h"
#include <iostream>
#include <iterator>
#include <memory>
#include <spdlog/common.h>
#include <spdlog/details/registry.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <vector>

void setup_logger() {
  std::vector<spdlog::sink_ptr> sinks;

  auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
  console_sink->set_level(spdlog::level::debug);
  sinks.push_back(console_sink);

  auto rotating_file_sink =
      std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
          "logs/rotating.txt", 1024 * 1024 * 5, 3);
  rotating_file_sink->set_level(spdlog::level::info);
  sinks.push_back(rotating_file_sink);

  auto logger =
      std::make_shared<spdlog::logger>("my_logger", begin(sinks), end(sinks));
  logger->set_level(spdlog::level::trace);
  spdlog::register_logger(logger);
  spdlog::set_default_logger(logger);
}

int main() {
  try {
    setup_logger();
    spdlog::info("Logger setup을 시작합니다...");

    spdlog::debug("이 메시지는 콘솔에만 보입니다.");
    spdlog::info("프로그램 시작! 콘솔과 파일 모두에 기록됩니다.");
    spdlog::warn("설정 값을 찾을 수 없습니다.");

    for (int i = 0; i < 10; ++i) {
      spdlog::info("반복문 실행 중: {}", i);
    }

    spdlog::error("치명적인 오류 발생!");

    spdlog::shutdown();
  } catch (const spdlog::spdlog_ex &ex) {
    std::cerr << "Log 초기화 실패: " << ex.what() << std::endl;
    return -1;
  }
  return -1;
}
