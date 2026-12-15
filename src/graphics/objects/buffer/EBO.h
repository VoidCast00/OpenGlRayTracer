#ifndef EBO_CLASS_H
#define EBO_CLASS_H

#include <cstddef>
#include <span>
#include<glad/glad.h>
#include "graphics//objects/GLObject.h"

//Element Buffer Objects=====================

class EBO : public GLObject
{
public:

	EBO();
	~EBO();
	void setBufferData(std::span<const std::byte> data) const;
	void init();
};

#endif