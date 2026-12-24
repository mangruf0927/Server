#ifndef FILEGUARD_H_
#define FILEGUARD_H_

#include <string>
#include <cstdio>

class FileGuard
{
private:
	std::string _fileName;
	FILE* _file = nullptr;

public:
	explicit FileGuard(std::string fileName);
	~FileGuard();

	// 복사 금지
	FileGuard(const FileGuard &other) = delete;
	FileGuard &operator=(const FileGuard &other) = delete;

	// 이동 허용
	FileGuard(FileGuard&& other) noexcept;
	FileGuard& operator=(FileGuard&& other) noexcept;
};

#endif

