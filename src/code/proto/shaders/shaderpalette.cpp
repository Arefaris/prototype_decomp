// proto::ShaderPalette: see the header. The file name (code/proto/shaders/) and the names are guesses.
#include "code/proto/shaders/shaderpalette.h"
#include "code/engine/render/async/drawable.h"
#include "code/pure3d/primitive.h"

namespace proto
{
	// The scalar deleting destructor the compiler writes for the destructor below
	// FUNCTION: ENGINE 0x102A6140

	// The arrays' destructors free the data, then the entries
	// FUNCTION: ENGINE 0x10299840
	void ShaderInputPatchFloat1::AddShaderInput(pure3d::pddiShaderInputInitData* data)
	{
		data->AddFloat(1, name.name, value);
	}

	// FUNCTION: ENGINE 0x10299860
	void ShaderInputPatchFloat1::AddBinding(engine::render::Drawable drawable)
	{
		drawable.SetBindingFloat(name.name, value);
	}

	// FUNCTION: ENGINE 0x102997B0
	void ShaderInputPatchBool::AddShaderInput(pure3d::pddiShaderInputInitData* data)
	{
		data->AddBool(6, name.name, value);
	}

	// FUNCTION: ENGINE 0x102997D0
	void ShaderInputPatchBool::AddBinding(engine::render::Drawable drawable)
	{
		drawable.SetBindingBool(name.name, value);
	}

	// FUNCTION: ENGINE 0x102A60B0
	ShaderPalette::~ShaderPalette()
	{
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1007EEE0
// FUNCTION: ENGINE 0x102A5AF0
// FUNCTION: ENGINE 0x102A5C10
// FUNCTION: ENGINE 0x102A5F90
