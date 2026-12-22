// The lighting scene (code/pure3d/lighting/lightingscene.cpp, path from the asserts). Names are guesses.
#include "code/pure3d/light.h"
#include "code/pure3d/lighting.h"
#include "code/pure3d/lightselection.h"

namespace pure3d
{
	unsigned int gLastLightGroup;

	// FUNCTION: ENGINE 0x10756350
	bool LightingScene::Contains(Light* light)
	{
		LightArray* list;
		if (light->unknown214 == 0xFFFF)
		{
			list = &unbounded;
		}
		else
		{
			list = &bounded;
		}
		Light** found = list->begin;
		for (; found != list->end && *found != light; found++)
		{
		}
		return found != list->end;
	}

	// FUNCTION: ENGINE 0x10756500
	bool LightingScene::RemoveLight(Light* light)
	{
		bool isUnbounded = light->unknown214 == 0xFFFF;
		LightArray* list = isUnbounded ? &unbounded : &bounded;
		Light** found = list->begin;
		for (; found != list->end; found++)
		{
			if (*found == light)
			{
				goto erase;
			}
		}
		return false;
	erase:
		list->end--;
		if (found < list->end)
		{
			*found = *list->end;
		}
		if (!isUnbounded)
		{
			visibility::Client client;
			light->Unknown1075A730(&client);
			client.Unregister();
			client.Clear();
			light->SetClient(&client);
		}
		light->Release();
		return true;
	}

	// FUNCTION: ENGINE 0x10756830
	void LightArray::Resize(unsigned int count, Light* const& fill)
	{
		if (begin == 0)
		{
			Reserve(count);
		}
		unsigned int size = end - begin;
		if (count > size)
		{
			Insert(end, count - size, fill);
		}
		else if (count < size)
		{
			Erase(begin + count, end);
		}
	}

	// FUNCTION: ENGINE 0x10756890
	bool LightingScene::AddLight(Light* light)
	{
		if (light == 0)
		{
			return false;
		}
		bool isUnbounded = light->GetDecay()->GetKind() == 0;
		LightArray* list = isUnbounded ? &unbounded : &bounded;
		if (list->end == list->capacity)
		{
			return false;
		}
		if (list->end < list->capacity)
		{
			Light** place = list->end++;
			if (place != 0)
			{
				*place = light;
			}
		}
		if (!isUnbounded)
		{
			visibility::Client client = server->FindUnusedClient(4);
			if (client.IsRegistered())
			{
				client.Register(true);
				light->SetClient(&client);
				Unknown107566A0(light);
			}
		}
		else
		{
			visibility::Client client;
			light->SetClient(&client);
		}
		light->AddRef();
		return true;
	}

	// FUNCTION: ENGINE 0x10756AA0
	// EQUIVALENT: the engine's copy loop is unrolled four times (the members loaded once for the unrolled part);
	// our compiler keeps the plain loop for every form tried
	void LightingScene::GetLights(LightArray* lights, const unsigned int* region)
	{
		unsigned int count = query.Select(indicesBegin, indicesEnd - indicesBegin, region);
		Light* none = 0;
		lights->Resize(count, none);
		for (unsigned int i = 0; i < count; i++)
		{
			lights->begin[i] = this->lights[indicesBegin[i]];
		}
	}

	// FUNCTION: ENGINE 0x10757A10
	bool LightGroupTable::Contains(Light* light)
	{
		return scene->Contains(light);
	}

	// FUNCTION: ENGINE 0x10757A80
	int LightingScene::GetBoundedCount()
	{
		return bounded.Size();
	}

	// FUNCTION: ENGINE 0x10757A90
	// FUNCTION: ENGINE 0x10756630
	int LightingScene::CollectLights(LightList* out)
	{
		CollectUnboundedLights(out);
		int count = 0;
		for (Light** i = bounded.begin; i != bounded.end; i++)
		{
			Light* light = *i;
			if (light->GetUnknown158())
			{
				if (out->end == out->capacity)
				{
					return out->end - out->begin;
				}
				out->PushBack(light);
				count++;
			}
		}
		return count;
	}

	// FUNCTION: ENGINE 0x107565C0
	int LightingScene::CollectUnboundedLights(LightList* out)
	{
		int count = 0;
		for (Light** i = unbounded.begin; i != unbounded.end; i++)
		{
			Light* light = *i;
			if (light->GetUnknown158())
			{
				if (out->end == out->capacity)
				{
					return out->end - out->begin;
				}
				out->PushBack(light);
				count++;
			}
		}
		return count;
	}

	int LightingScene::GetUnboundedCount()
	{
		return unbounded.Size();
	}

	// FUNCTION: ENGINE 0x10757AA0
	// EQUIVALENT: the same four loads and two subtractions; the engine reads the first list into eax, ours the second (83.3 %)
	int LightGroupTable::GetLightCount()
	{
		return scene->bounded.Size() + scene->unbounded.Size();
	}

	// FUNCTION: ENGINE 0x10757AC0
	Entity* LightGroupTable::FindGroup(const core::Name<core::CaseSensitiveKey>* name)
	{
		Entity* last = groups[gLastLightGroup];
		if (last->mName == *name)
		{
			return last;
		}
		for (unsigned int i = 0; i < 0x20; i++)
		{
			if (groups[i]->mName == *name)
			{
				Entity* found = groups[i];
				gLastLightGroup = i;
				return found;
			}
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10756EE0
	void Unknown10756EE0()
	{
	}

	// FUNCTION: ENGINE 0x10756F10
	void Unknown10756F10()
	{
	}

	// FUNCTION: ENGINE 0x10757110
	void Unknown10757110()
	{
	}

	// FUNCTION: ENGINE 0x107579D0
	float Unknown107579D0()
	{
		return 0.0f;
	}

	// FUNCTION: ENGINE 0x107579E0
	void Unknown107579E0()
	{
	}

	// FUNCTION: ENGINE 0x10757A30
	int Unknown10757A30()
	{
		return 32;
	}
}
