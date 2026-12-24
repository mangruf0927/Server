#define _CRT_SECURE_NO_WARNINGS

#include "FileGuard.h"
#include <utility>

FileGuard::FileGuard(std::string fileName)
    : _fileName(std::move(fileName))
{
    _file = std::fopen(_fileName.c_str(), "r");
}

FileGuard::~FileGuard()
{
    if (_file != nullptr)
    {
        std::fclose(_file);
        _file = nullptr;
    }
}

FileGuard::FileGuard(FileGuard&& other) noexcept
    : _fileName(std::move(other._fileName)), _file(other._file)
{
    other._file = nullptr;
}

FileGuard& FileGuard::operator=(FileGuard&& other) noexcept
{
    if (this != &other)
    {
        if (_file != nullptr)
        {
            std::fclose(_file);
        }

        _fileName = std::move(other._fileName);
        _file = other._file;

        other._file = nullptr;
    }

    return *this;
}