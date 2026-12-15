#ifndef VBO_CLASS_H
#define VBO_CLASS_H

#include <span>
#include <cstddef>
#include<glad/glad.h>
#include "graphics/objects/GLObject.h"

#include "util/vertex.h"

//Vertex Buffer Object =====================================

class VBO: public GLObject
{

public:
	VBO();
	~VBO();
	void init();
	void setBufferData(std::span<const std::byte> data) const;

};

//VERTEX BUFFER OBJECT ========================================

#endif
