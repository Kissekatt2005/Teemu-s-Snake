#pragma once

#include <string>

struct Image;
struct Sound;
struct ResourceImpl;

struct ResourceManager
{
	ResourceManager(ResourceImpl& impl) : impl(impl) {};
	~ResourceManager() {};
	
private:
	ResourceImpl& impl;
};
