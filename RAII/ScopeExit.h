#ifndef SCOPEEXIT_H_
#define SCOPEEXIT_H_

#include <functional>
#include <utility>

class ScopeExit
{
private:
	std::function<void()> _func;

public:
	ScopeExit() = default;
	explicit ScopeExit(std::function<void()> func);
	~ScopeExit();

	ScopeExit(const ScopeExit& other) = delete;
	ScopeExit& operator=(const ScopeExit& other) = delete;

	ScopeExit(ScopeExit&& other) noexcept;
	ScopeExit& operator=(ScopeExit&& other) = delete;
};

#endif // !SCOPEEXIT_H_
