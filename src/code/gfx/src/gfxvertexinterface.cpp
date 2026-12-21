// The vertex writers of the Scaleform GFx library inside the engine DLL (file name guessed).
#include "code/gfx/gfxvertexinterface.h"

// FUNCTION: ENGINE 0x10A74C30
void GFxVertexInterface::SetPointColor(void* vertex, float x, float y, unsigned int color)
{
}

// FUNCTION: ENGINE 0x10A74C40
void GFxVertexInterface::SetPoint(void* vertex, float x, float y)
{
}

// FUNCTION: ENGINE 0x10A74C50
void GFxVertexInterface::GetPoint(const void* vertex, float* x, float* y)
{
	*x = 0.0f;
	*y = 0.0f;
}

// FUNCTION: ENGINE 0x10A74C70
void GFxVertexInterface::SetColor(void* vertex, unsigned int color)
{
}

// FUNCTION: ENGINE 0x10A74C80
void GFxVertexInterface::SetFactors(void* vertex, unsigned int factors)
{
}

// FUNCTION: ENGINE 0x10A74C90
unsigned int GFxVertexInterface::GetColor(const void* vertex)
{
	return 0;
}

// FUNCTION: ENGINE 0x10A74CA0
unsigned int GFxVertexInterface::GetFactors(const void* vertex)
{
	return 0;
}

// FUNCTION: ENGINE 0x10A74CD0
void GFxVertexInterface_XY16i::SetPointColor(void* vertex, float x, float y, unsigned int color)
{
	Vertex* out = (Vertex*)vertex;
	out->x = (short)x;
	out->y = (short)y;
}

// FUNCTION: ENGINE 0x10A74CF0
void GFxVertexInterface_XY16i::SetPoint(void* vertex, float x, float y)
{
	Vertex* out = (Vertex*)vertex;
	out->x = (short)x;
	out->y = (short)y;
}

// FUNCTION: ENGINE 0x10A74D10
void GFxVertexInterface_XY16i::GetPoint(const void* vertex, float* x, float* y)
{
	const Vertex* in = (const Vertex*)vertex;
	*x = in->x;
	*y = in->y;
}

// FUNCTION: ENGINE 0x10A74DE0
void GFxVertexInterface_XY16iC32::SetPointColor(void* vertex, float x, float y, unsigned int color)
{
	Vertex* out = (Vertex*)vertex;
	out->x = (short)x;
	out->y = (short)y;
	out->color = color;
}

// FUNCTION: ENGINE 0x10A74E10
void GFxVertexInterface_XY16iC32::SetPoint(void* vertex, float x, float y)
{
	Vertex* out = (Vertex*)vertex;
	out->x = (short)x;
	out->y = (short)y;
}

// FUNCTION: ENGINE 0x10A74E30
void GFxVertexInterface_XY16iC32::GetPoint(const void* vertex, float* x, float* y)
{
	const Vertex* in = (const Vertex*)vertex;
	*x = in->x;
	*y = in->y;
}

// FUNCTION: ENGINE 0x10A74E60
void GFxVertexInterface_XY16iC32::SetColor(void* vertex, unsigned int color)
{
	((Vertex*)vertex)->color = color;
}

// FUNCTION: ENGINE 0x10A74E70
unsigned int GFxVertexInterface_XY16iC32::GetColor(const void* vertex)
{
	return ((const Vertex*)vertex)->color;
}

// FUNCTION: ENGINE 0x10A74EA0
void GFxVertexInterface_XY16iCF32::SetPointColor(void* vertex, float x, float y, unsigned int color)
{
	Vertex* out = (Vertex*)vertex;
	out->x = (short)x;
	out->y = (short)y;
	out->color = color;
	out->factors = 0;
}

// FUNCTION: ENGINE 0x10A74ED0
void GFxVertexInterface_XY16iCF32::SetPoint(void* vertex, float x, float y)
{
	Vertex* out = (Vertex*)vertex;
	out->x = (short)x;
	out->y = (short)y;
}

// FUNCTION: ENGINE 0x10A74EF0
void GFxVertexInterface_XY16iCF32::GetPoint(const void* vertex, float* x, float* y)
{
	const Vertex* in = (const Vertex*)vertex;
	*x = in->x;
	*y = in->y;
}

// FUNCTION: ENGINE 0x10A74F20
void GFxVertexInterface_XY16iCF32::SetColor(void* vertex, unsigned int color)
{
	((Vertex*)vertex)->color = color;
}

// FUNCTION: ENGINE 0x10A74F30
unsigned int GFxVertexInterface_XY16iCF32::GetColor(const void* vertex)
{
	return ((const Vertex*)vertex)->color;
}

// FUNCTION: ENGINE 0x10A74F40
void GFxVertexInterface_XY16iCF32::SetFactors(void* vertex, unsigned int factors)
{
	((Vertex*)vertex)->factors = factors;
}

// FUNCTION: ENGINE 0x10A74F50
unsigned int GFxVertexInterface_XY16iCF32::GetFactors(const void* vertex)
{
	return ((const Vertex*)vertex)->factors;
}
