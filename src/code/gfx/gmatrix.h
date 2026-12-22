// GMatrix2D of the Scaleform GFx library inside the engine DLL: a 2 by 3 matrix of floats (the last column is the
// translation). Names are guesses (the RTTI has none; the labels of the functions give the class).
#ifndef GFX_GMATRIX_H
#define GFX_GMATRIX_H

#include "code/gfx/grect.h"

class GMatrix2D
{
public:
	// 0x1095CAF0
	GMatrix2D();
	// 0x1095DDD0: a copy of another matrix
	GMatrix2D(const GMatrix2D& other);
	// 0x1095F550: copies another matrix and answers this one
	GMatrix2D& operator=(const GMatrix2D& other);
	// 0x1095DE00: the scales, the shears and the translation
	GMatrix2D(float sx, float shx, float shy, float sy, float tx, float ty);
	// 0x1095DE50: the matrix of a rotation by angle (radians)
	static void MakeRotation(GMatrix2D* matrix, float angle);
	// 0x1095CB00: copies another matrix
	void SetMatrix(const GMatrix2D& other);
	// 0x1095CB30: the scales, the shears and the translation
	void SetMatrix(float sx, float shx, float shy, float sy, float tx, float ty);
	// 0x1095CB80: moves the translation
	GMatrix2D& Translate(float x, float y);
	// 0x10965FD0
	void SetIdentity();
	// 0x10966450: this becomes the matrix applied before this one
	void Prepend(const GMatrix2D& matrix);

	// 0x10966A10: the box of the rectangle's corners as the matrix moves them
	GRectF EncloseTransform(const GRectF& rect) const;

	float M[2][3];
};

#endif
