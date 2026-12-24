#include "ScopedHandle.h"

ScopedHandle::ScopedHandle(HANDLE handle, decltype(&::CloseHandle) deleter) noexcept
    : _handle(handle), _deleter(deleter)
{
}

ScopedHandle::~ScopedHandle()
{
    Reset();
}

ScopedHandle::ScopedHandle(ScopedHandle &&other) noexcept
    : _handle(other._handle), _deleter(other._deleter)
{
    other._handle = INVALID_HANDLE_VALUE;
    other._deleter = nullptr;
}

ScopedHandle &ScopedHandle::operator=(ScopedHandle &&other) noexcept
{
    if (this != &other)
    {
        Reset(other._handle, other._deleter);

        other._handle = INVALID_HANDLE_VALUE;
        other._deleter = nullptr;
    }
    return *this;
}

bool ScopedHandle::IsValid() const noexcept
{
    return _handle != nullptr && _handle != INVALID_HANDLE_VALUE && _deleter != nullptr;
}

void ScopedHandle::Reset(HANDLE handle, decltype(&::CloseHandle) deleter) noexcept
{
    if (IsValid())
    {
        _deleter(_handle);
    }
    _handle = handle;
    _deleter = deleter;
}
