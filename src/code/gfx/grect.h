// A rectangle of floats of the Scaleform GFx library inside the engine DLL (the name is a guess).
#ifndef GFX_GRECT_H
#define GFX_GRECT_H

class GRectF
{
public:
	GRectF()
	{
	}
	GRectF(float left, float top, float right, float bottom)
	{
		Left = left;
		Top = top;
		Right = right;
		Bottom = bottom;
	}
	GRectF(const GRectF& other)
	{
		Left = other.Left;
		Top = other.Top;
		Right = other.Right;
		Bottom = other.Bottom;
	}

	GRectF& operator=(const GRectF& other)
	{
		SetRect(other.Left, other.Top, other.Right, other.Bottom);
		return *this;
	}
	template<class Point>
	bool Contains(const Point& point) const
	{
		return point.x <= Right && point.x >= Left && point.y <= Bottom && point.y >= Top;
	}
	void SetRect(float left, float top, float right, float bottom)
	{
		Left = left;
		Top = top;
		Right = right;
		Bottom = bottom;
	}

	float Left;
	float Top;
	float Right;
	float Bottom;
};

#endif
