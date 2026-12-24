#ifndef SCOPEDHANDLE_H_
#define SCOPEDHANDLE_H_

#include <windows.h>

class ScopedHandle
{
private:
    HANDLE _handle = INVALID_HANDLE_VALUE;
    decltype(&::CloseHandle) _deleter = nullptr;

public:
    ScopedHandle() noexcept = default;
    explicit ScopedHandle(HANDLE handle, decltype(&::CloseHandle) deleter) noexcept;

    ~ScopedHandle();

    ScopedHandle(const ScopedHandle &) = delete;
    ScopedHandle &operator=(const ScopedHandle &) = delete;

    ScopedHandle(ScopedHandle &&other) noexcept;
    ScopedHandle &operator=(ScopedHandle &&other) noexcept;

    HANDLE Get() const noexcept { return _handle; }
    bool IsValid() const noexcept;
    void Reset(HANDLE handle = INVALID_HANDLE_VALUE, decltype(&::CloseHandle) deleter = nullptr) noexcept;
};

#endif