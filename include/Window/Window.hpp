#pragma once
#include <vector>

class Window
{
public:
	virtual void* GetNativeHandle() = 0;

	virtual std::vector<const char*> GetRequiredExtensions() = 0;

	virtual void cleanUp() = 0;
private:

};