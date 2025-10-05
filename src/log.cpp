#include "Gyros/common.h"
#include <iostream>
#include <mutex>

static std::mutex OUTPUT_GUARD;

void Gyros::LogMessage(const std::string& message, bool flush) {
	std::lock_guard<std::mutex> guard(OUTPUT_GUARD);
	std::cout << message << "\n";
	if (flush)
		std::cout.flush();
}