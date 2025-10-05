//Simple functionality used all throughout Gyros

#pragma once

#include <format>
#include <stdexcept>
#include <stacktrace>
#include <memory>

#define GS_ERROR(...) Gyros::LogMessage("\033[91m" + std::format(__VA_ARGS__) + "\033[0m", true)
#define GS_WARN(...) Gyros::LogMessage("\033[93m" + std::format(__VA_ARGS__) + "\033[0m", false)
#define GS_INFO(...) Gyros::LogMessage("\033[92m" + std::format(__VA_ARGS__) + "\033[0m", false)
#define GS_TRACE(...) Gyros::LogMessage(std::format(__VA_ARGS__), false)

#define GS_WARN_IF(condition) if(condition) { GS_WARN(#condition); }

#define THROW(...) throw std::runtime_error(std::format("{}: {}", std::format(__VA_ARGS__), std::stacktrace::current()))

#define THROW_IF_MESSAGE(condition, ...) if(condition) { THROW(__VA_ARGS__); }
#define THROW_IF(condition) THROW_IF_MESSAGE(condition, #condition)

#define THROW_IFN_MESSAGE(condition, ...) THROW_IF_MESSAGE(!(condition), __VA_ARGS__)
#define THROW_IFN(condition) THROW_IF(!(condition))

#define GS_ASSERT(condition) if(!(condition)) { GS_ERROR(#condition); std::terminate(); }
#define GS_ASSERT_MESSAGE(condition, ...) if(!(condition)) { GS_ERROR(__VA_ARGS__); std::terminate(); }

namespace Gyros {

	template <typename T>
	using Ref = std::shared_ptr<T>;

	template <typename T, typename... ARGUMENT_TYPES>
	Ref<T> MakeRef(ARGUMENT_TYPES&&... args) {
		return std::make_shared<T>(std::forward<ARGUMENT_TYPES>(args)...);
	}

	template <typename T>
	Ref<T> CopyRef(Ref<T> original) {
		return MakeRef<T>(*original);
	}

	template <typename T, typename U>
	Ref<T> CastRef(const Ref<U>& ref) {
		return std::static_pointer_cast<T>(ref);
	}

	template <typename T, typename U>
	Ref<T> CastRefDynamic(const Ref<U>& ref) {
		return std::dynamic_pointer_cast<T>(ref);
	}

	template <typename T>
	using UniqueRef = std::unique_ptr<T>;

	template <typename T, typename... ARGUMENT_TYPES>
	UniqueRef<T> MakeUniqueRef(ARGUMENT_TYPES&&... args) {
		return std::make_unique<T>(std::forward<ARGUMENT_TYPES>(args)...);
	}

	void LogMessage(const std::string& message, bool flush);
}