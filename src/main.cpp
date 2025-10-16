#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/spdlog.h"

#include <vector>

void setup_logger() {
  // 1. Sink 리스트 생성
  std::vector<spdlog::sink_ptr> sinks;

  // 2. 콘솔 Sink 추가 (레벨: debug 이상)
  auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
  console_sink->set_level(spdlog::level::debug);
  sinks.push_back(console_sink);

  // 3. 회전 파일 Sink 추가 (레벨: info 이상)
  // - "logs/rotating.txt" 파일에 기록
  // - 파일 하나당 최대 5MB, 총 3개의 파일 유지 (rotating.txt, rotating.1.txt,
  // ...)
  // auto rotating_file_sink =
  //     std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
  //         "logs/rotating.txt", 1024 * 1024 * 5, 3);
  // rotating_file_sink->set_level(spdlog::level::info);
  // sinks.push_back(rotating_file_sink);

  // 4. Sink 리스트를 사용하는 로거 생성 및 등록
  auto logger =
      std::make_shared<spdlog::logger>("my_logger", begin(sinks), end(sinks));
  logger->set_level(
      spdlog::level::trace); // 로거 자체의 최소 레벨은 가장 낮은 trace로 설정
  spdlog::register_logger(logger);
  spdlog::set_default_logger(logger);
}

int main() {
  spdlog::info("Logger setup을 시작합니다...");
  setup_logger();

  spdlog::debug("이 메시지는 콘솔에만 보입니다.");
  spdlog::info("프로그램 시작! 콘솔과 파일 모두에 기록됩니다.");
  spdlog::warn("설정 값을 찾을 수 없습니다.");

  for (int i = 0; i < 10; ++i) {
    spdlog::info("반복문 실행 중: {}", i);
  }

  spdlog::error("치명적인 오류 발생!");

  return 0;
}
