#include "ScopeExit.h"

ScopeExit::ScopeExit(std::function<void()> func)
	: _func(std::move(func))
{
}

ScopeExit::~ScopeExit()
{
	if(_func) _func();
}

ScopeExit::ScopeExit(ScopeExit&& other) noexcept
	: _func(std::move(other._func))
{
	other._func = nullptr;
}

