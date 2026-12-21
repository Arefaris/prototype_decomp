// pure3d::ShaderAnimationController (unit around 0x1072E570 - 0x1072EA40; file name guessed from the class). Names are
// guesses.
#include "code/content/loadmanager.h"
#include "code/core/refptr.h"
#include "code/pure3d/channel.h"
#include "code/pure3d/loaders/shaderloader.h"
#include "code/pure3d/pddi/dx9/dxcontext.h"
#include "code/pure3d/primitive.h"
#include "code/pure3d/shader.h"

namespace pure3d
{
	// FUNCTION: ENGINE 0x1072E570
	ShaderAnimationController::ShaderAnimationController() : mShader(0)
	{
	}

	// FUNCTION: ENGINE 0x1072E5F0
	ShaderAnimationController::~ShaderAnimationController()
	{
		core::SafeRelease(mShader);
	}

	// FUNCTION: ENGINE 0x1072E9B0
	ShaderAnimationController::ShaderAnimationController(const ShaderAnimationController& other) : SimpleFrameController(other)
	{
		mShader = 0;
		SetBindingSource(const_cast<ShaderAnimationController&>(other).GetShader());
	}

	// FUNCTION: ENGINE 0x1072E590
	bool ShaderAnimationController::Unknown25()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x1072E5E0
	Shader* ShaderAnimationController::GetShader()
	{
		return mShader;
	}

	// FUNCTION: ENGINE 0x1072E5A0
	bool ShaderAnimationController::IsSupported(Animation* animation)
	{
		if (animation != 0 && animation->mGroupCount > 0)
		{
			return animation->mType == 0x44414853 || animation->mType == 0x584554;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x1072E630
	// NONMATCHING: the flow and the stack frame are the engine's, but the compiler picks other scratch registers (eax /
	// edx / ecx swapped around the virtual GetType call and the pushed addresses), and the texture case loads the shader
	// once before the test (35.7 %)
#ifdef NONMATCHING
	void ShaderAnimationController::Unknown5()
	{
		unsigned int colourValue;
		float floatValue;
		int intValue;
		Entity* entity;
		math::Vector4 colour;
		Float2 float2Value;
		math::Vector vectorValue;
		math::Matrix matrix;
		bool boolValue;
		AnimationGroup* group = mAnimation->GetGroup(0);
		for (int i = 0; i < (int)group->mChannelCount; i++)
		{
			Channel* channel = group->GetChannel(i);
			core::Name<core::CaseInsensitiveKey32> none((const char*)0, 1);
			bool named = channel->name != none;
			core::Name<core::CaseInsensitiveKey32> name;
			if (named)
			{
				name = channel->name;
			}
			else
			{
				ShaderLoader* loader = dynamic_cast<ShaderLoader*>(content::gLoadManager->GetLoader(0x11000));
				core::Name<core::CaseInsensitiveKey32> loaderName(loader->GetInputName(channel->unknown8), 1);
				name = loaderName;
			}
			unsigned int type = channel->GetType();
			switch (type)
			{
			case 0x544E45:
				((EntityChannel*)channel)->GetValue(mFrame, &entity);
				{
					Texture* texture = dynamic_cast<Texture*>(entity);
					Shader* shader = mShader;
					if (texture != 0)
					{
						shader->shader->SetTexture(name, texture->info);
					}
					else
					{
						shader->shader->SetTexture(name, 0);
					}
				}
				break;
			case 0x524C43:
				((ColourChannel*)channel)->GetValue(mFrame, &colourValue);
				colour.x = (float)(int)((colourValue >> 16) & 0xFF) * (1.0f / 255.0f);
				colour.y = (float)(int)((colourValue >> 8) & 0xFF) * (1.0f / 255.0f);
				colour.z = (float)(int)(colourValue & 0xFF) * (1.0f / 255.0f);
				colour.w = (float)(int)(colourValue >> 24) * (1.0f / 255.0f);
				mShader->shader->SetColour(name, colour);
				break;
			case 0x544E49:
				((IntChannel*)channel)->GetValue(mFrame, &intValue);
				mShader->shader->SetFloat(name, (float)intValue);
				break;
			case 0x544F52:
				((RotationChannel*)channel)->mKeys.Evaluate(mFrame, &matrix);
				mShader->shader->SetMatrix(name, (const float*)&matrix);
				break;
			case 0x31544C46:
				((Float1Channel*)channel)->GetValue(mFrame, &floatValue);
				mShader->shader->SetFloat(name, floatValue);
				break;
			case 0x54434556:
				((VectorChannel*)channel)->mKeys.Evaluate(FrameTime(mFrame), &vectorValue);
				mShader->shader->SetVector3(name, vectorValue);
				break;
			case 0x4C4F4F42:
				((BoolChannel*)channel)->GetValue(mFrame, &boolValue);
				mShader->shader->SetFloat(name, (float)boolValue);
				break;
			case 0x32544C46:
				((Float2Channel*)channel)->GetValue(mFrame, &float2Value);
				mShader->shader->SetVector2(name, (float*)&float2Value);
				break;
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x1072EA10
	void ShaderAnimationController::SetTarget(Entity* target)
	{
		SetBindingSource(dynamic_cast<Shader*>(target));
	}

	// FUNCTION: ENGINE 0x1072E9F0
	ShaderAnimationController* ShaderAnimationController::Clone()
	{
		return new ShaderAnimationController(*this);
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1072E990
