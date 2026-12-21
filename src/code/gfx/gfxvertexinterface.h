// How the tessellated shapes of the Scaleform GFx library inside the engine DLL write their vertices: an interface and
// its implementations for three vertex layouts (class names from the RTTI, slot names are guesses).
#ifndef GFX_GFXVERTEXINTERFACE_H
#define GFX_GFXVERTEXINTERFACE_H

class GFxVertexInterface
{
public:
	virtual ~GFxVertexInterface()
	{
	}
	// a shape point with a colour, a point without one, the position of a vertex
	virtual void SetPointColor(void* vertex, float x, float y, unsigned int color);
	virtual void SetPoint(void* vertex, float x, float y);
	virtual void GetPoint(const void* vertex, float* x, float* y);
	virtual void SetColor(void* vertex, unsigned int color);
	virtual void SetFactors(void* vertex, unsigned int factors);
	virtual unsigned int GetColor(const void* vertex);
	virtual unsigned int GetFactors(const void* vertex);
};

// Two 16 bit coordinates
class GFxVertexInterface_XY16i : public GFxVertexInterface
{
public:
	struct Vertex
	{
		short x;
		short y;
	};

	virtual void SetPointColor(void* vertex, float x, float y, unsigned int color);
	virtual void SetPoint(void* vertex, float x, float y);
	virtual void GetPoint(const void* vertex, float* x, float* y);
};

// Coordinates and a colour
class GFxVertexInterface_XY16iC32 : public GFxVertexInterface
{
public:
	struct Vertex
	{
		short x;
		short y;
		unsigned int color;
	};

	virtual void SetPointColor(void* vertex, float x, float y, unsigned int color);
	virtual void SetPoint(void* vertex, float x, float y);
	virtual void GetPoint(const void* vertex, float* x, float* y);
	virtual void SetColor(void* vertex, unsigned int color);
	virtual unsigned int GetColor(const void* vertex);
};

// Coordinates, a colour and the blend factors
class GFxVertexInterface_XY16iCF32 : public GFxVertexInterface
{
public:
	struct Vertex
	{
		short x;
		short y;
		unsigned int color;
		unsigned int factors;
	};

	virtual void SetPointColor(void* vertex, float x, float y, unsigned int color);
	virtual void SetPoint(void* vertex, float x, float y);
	virtual void GetPoint(const void* vertex, float* x, float* y);
	virtual void SetColor(void* vertex, unsigned int color);
	virtual void SetFactors(void* vertex, unsigned int factors);
	virtual unsigned int GetColor(const void* vertex);
	virtual unsigned int GetFactors(const void* vertex);
};

#endif
