// pure3d primitives and their per-instance states (RTTI names pure3d::Primitive, pure3d::PrimitiveState and the
// states derived from it: MeshState, SkinState, GpuSkinState, ParticleSystemState), the frame controllers that animate
// them (pure3d::FrameController and its subclasses) and the particle generators. Only what the engine's render units
// use so far; layouts are partial and all methods are in other units (pure3d). The type values at Primitive +0x14
// are inferred from the casts that follow the checks: 4 is a SkinState, 0x10 a ParticleSystemState.
#ifndef PURE3D_PRIMITIVE_H
#define PURE3D_PRIMITIVE_H

#include "code/core/asynctask.h"
#include "code/container/arraydynamic.h"
#include "code/core/name.h"
#include "code/math/pddicolour.h"
#include "code/math/aabb.h"
#include "code/math/sphere.h"
#include "code/math/matrix.h"
#include "code/pure3d/animation.h"
#include "code/math/vector.h"
#include "code/math/vector2.h"
#include "code/math/vector4.h"
#include "code/pure3d/effects/multiarray.h"
#include "code/pure3d/effects/particledata.h"
#include "code/pure3d/entity.h"
#include "code/pure3d/framecontroller.h"
#include "code/pure3d/pose.h"
#include "code/pure3d/shaderparameters.h"

struct IDirect3DQuery9;

namespace pure3d
{
	class PartBinding;
	class dxVertexBuffer;
	class Mesh;
	class dxIndexBuffer;
	class Shader;
	class PrimBuffer;
	class PrimitiveState;
	struct PrimStreamParameters;

	class dxTexture;
	struct TextureDescription;

	// A texture of the engine (0x18 bytes): the Direct3D 9 texture it keeps at +0x10 (the word after it is never set)
	class Texture : public Entity
	{
	public:
		// 0x10729AE0 / 0x1072A0E0
		Texture();
		virtual ~Texture();

		// 0x10729B00: makes the device texture the description asks for (a copy of the other texture's image when
		// one is given) and keeps a reference to it; false when the device cannot make it (name guess)
		bool Create(const TextureDescription* description, const Texture* source);
		// 0x1072A100: holds another device texture, letting go of the one held (name guess)
		void SetInfo(dxTexture* newInfo);

		dxTexture* info;
		unsigned int unknown14;
	};

	// The settings of a sampler input as the chunk packs them: a word and the bit fields (the unit 0x106139F0 reads)
	struct SamplerSetting
	{
		unsigned int unknown0;
		unsigned int h : 4;
		unsigned int g : 2;
		unsigned int f : 2;
		unsigned int e : 2;
		unsigned int d : 4;
		unsigned int c : 4;
		unsigned int b : 4;
		unsigned int a : 5;
		unsigned int rest : 5;
	};

	// One input of a shader (0x4C bytes): its name, a kind, a word that is never set and the value's 64 bytes (what they
	// hold depends on the kind: a bool, a float, a vector, a matrix, a sampler's packed settings)
	struct ShaderInputValue
	{
		// 0x1007EE60 for the name
		ShaderInputValue()
		{
		}

		union Words
		{
			unsigned int words[16];
			unsigned char flag;
			float number;
			float vector[16];
			// The sampler settings packed from a SamplerSetting (the low 27 bits; the rest is not set)
			struct Sampler
			{
				unsigned int h : 4;
				unsigned int g : 2;
				unsigned int f : 2;
				unsigned int e : 2;
				unsigned int d : 4;
				unsigned int c : 4;
				unsigned int b : 4;
				unsigned int a : 5;
				unsigned int rest : 5;
			} sampler;
		};

		// The copy is made member by member into a name constructed empty (0x10612A10)
		ShaderInputValue(const ShaderInputValue& other)
		{
			name = other.name;
			kind = other.kind;
			unknown8 = other.unknown8;
			value = other.value;
		}

		core::Name<core::CaseInsensitiveKey32> name;
		int kind;
		int unknown8;
		Words value;
	};

	// The inputs a description holds: a growable array of them (begin, end, end of storage; 0x10612A10 - 0x10612D20)
	class ShaderInputList
	{
	public:
		ShaderInputList()
		{
			begin = 0;
			end = 0;
			capacity = 0;
		}
		// 0x10612D20: the deleting destructor (0x10612C00 the destructor's body)
		~ShaderInputList()
		{
			end = begin;
			if (begin != 0)
			{
				operator delete[](begin);
			}
		}

		int Size() const
		{
			return (int)(end - begin);
		}
		int Capacity() const
		{
			return (int)(capacity - begin);
		}
		// Room for that many inputs (inline in both constructors of the description)
		void Reserve(unsigned int count)
		{
			if (count != 0)
			{
				begin = (ShaderInputValue*)operator new[](count * sizeof(ShaderInputValue));
				if (begin != 0)
				{
					end = begin;
					capacity = begin + count;
					return;
				}
			}
			else
			{
				begin = 0;
			}
			end = 0;
			capacity = 0;
		}
		// 0x10612C20: moves the inputs to a block of that many
		void Resize(int capacityCount);
		// 0x10612A10: false when the storage is full
		bool PushBack(const ShaderInputValue& input);

		ShaderInputValue* begin;
		ShaderInputValue* end;
		ShaderInputValue* capacity;
		int unknownC;
	};

	// The description of a shader's inputs (8 bytes, copied and destroyed out of line: 0x10612A70 / 0x10613840): a list
	// of the inputs and the xor of their names
	class pddiShaderInputInitData
	{
	public:
		// 0x10612990: an empty description (it allocates its array)
		pddiShaderInputInitData();
		pddiShaderInputInitData(const pddiShaderInputInitData& other);
		~pddiShaderInputInitData();

		// The value of the input of that kind and name (the name is made into a core::Name inside) (0x106138A0 - 0x10613990; the input keeps the default when
		// 0x10613870 is called instead)
		void SetBool(int kind, const char* name, bool value);
		void SetFloat(int kind, const char* name, float value);
		void SetVector2(int kind, const char* name, const float* value);
		void SetVector3(int kind, const char* name, const float* value);
		void SetVector4(int kind, const char* name, const float* value);
		void SetMatrix(int kind, const char* name, const float* value);
		// 0x106139F0: a sampler
		void SetSampler(int kind, const char* name, const SamplerSetting* value);
		// 0x10613870: the default value
		void SetDefault(int kind, const char* name);
		// 0x106139C0: a sampler with only its filter (name guess)
		void SetFilter(int kind, const char* name, unsigned int filter);

		// The inputs of a name that the description does not hold yet are added, the others keep their first value
		// (0x10612D50 default, 0x10612E60 bool, 0x10612F70 float, 0x10613080 / 0x106131A0 / 0x106132C0 vectors,
		// 0x106133F0 matrix, 0x106135A0 filter, 0x106136C0 sampler)
		void AddDefault(int kind, const core::Name<core::CaseInsensitiveKey32>& name);
		void AddBool(int kind, const core::Name<core::CaseInsensitiveKey32>& name, bool value);
		void AddFloat(int kind, const core::Name<core::CaseInsensitiveKey32>& name, float value);
		void AddVector2(int kind, const core::Name<core::CaseInsensitiveKey32>& name, const float* value);
		void AddVector3(int kind, const core::Name<core::CaseInsensitiveKey32>& name, const float* value);
		void AddVector4(int kind, const core::Name<core::CaseInsensitiveKey32>& name, const float* value);
		void AddMatrix(int kind, const core::Name<core::CaseInsensitiveKey32>& name, const float* value);
		void AddFilter(int kind, const core::Name<core::CaseInsensitiveKey32>& name, unsigned int filter);
		void AddSampler(int kind, const core::Name<core::CaseInsensitiveKey32>& name, const SamplerSetting* value);

		ShaderInputList* inputs;
		unsigned int hash;
	};

	// RTTI: pure3d::VertexOffsetList (base RefCounted, 3 slots, vftable 0x10E5DE74; 0x38 bytes): the offsets a
	// mesh's or a skin's state adds to the vertices (the expressions are mixed into it). Each kind has one entry per
	// vertex and is null when the list has none of that kind; the flag word at +8 says which kinds exist (the bits in
	// the comments below).
	class VertexOffsetList : public RefCounted
	{
	public:
		// A colour offset: the signed amounts added to the four bytes of a vertex colour (low byte first)
		struct ColourOffset
		{
			// 0x1073ED80
			ColourOffset();
			// 0x1073EDA0: does nothing (it makes the arrays of these carry a count in front)
			~ColourOffset()
			{
			}

			// 0x1073EDB0: the four amounts copied
			ColourOffset& operator=(const ColourOffset& other);
			// 0x1073EDE0 / 0x1073EE30: the sum and the difference of two offsets
			ColourOffset operator+(const ColourOffset& other) const;
			ColourOffset operator-(const ColourOffset& other) const;
			// 0x1073EE80 / 0x1073EEB0
			ColourOffset& operator+=(const ColourOffset& other);
			ColourOffset& operator-=(const ColourOffset& other);
			// 0x1073EEE0: sets all four amounts to zero
			void Clear();

			short x;
			short y;
			short z;
			short w;
		};

		// 0x1073F590: room for the offsets of count vertices, of the kinds the flags name (bits 4, 5, 14, 15, then one
		// bit for each of the four texture coordinate sets from bit 0 and one for each of the two colour sets from bit 6)
		VertexOffsetList(int count, unsigned int flags);
		// 0x1073F660: a copy (the same offsets, new storage)
		VertexOffsetList(const VertexOffsetList& other);
		// 0x1073F7E0
		virtual ~VertexOffsetList();
		// 0x1073F220
		void Prepare();
		// 0x1073F8B0: writes the vertices of the mesh into the buffer with the offsets added
		void ApplyTo(Mesh* mesh, dxVertexBuffer* buffer);
		// 0x1073F880: the flag word
		unsigned int GetFlags();
		// 0x1073F300 / 0x1073F350 / 0x1073F3A0 / 0x1073F400: make the storage of a kind (when it has none)
		void AllocatePositions();
		void AllocateNormals();
		void AllocateUnknown18();
		void AllocateTangents();
		// 0x1073F330 / 0x1073F380 / 0x1073F3E0 / 0x1073F440: let go of it
		void FreePositions();
		void FreeNormals();
		void FreeUnknown18();
		void FreeTangents();
		// 0x1073F460 / 0x1073F4D0 / 0x1073F540: the texture coordinate set or colour set with that number
		void AllocateTexCoords(int set);
		void AllocateColours(int set);
		void FreeColours(int set);
		// 0x1073EF40 / 0x1073EFB0 / 0x1073F020 / 0x1073F090: move the offset of a vertex towards the given one by weight
		void BlendPosition(int vertex, const math::Vector* target, float weight);
		void BlendNormal(int vertex, const math::Vector* target, float weight);
		void BlendUnknown18(int vertex, const math::Vector* target, float weight);
		void BlendTangent(int vertex, const math::Vector* target, float weight);
		// 0x1072EAA0 / 0x1072EAD0 / 0x1072EB00: set the offset of a vertex
		void SetPosition(int vertex, const math::Vector* offset);
		void SetNormal(int vertex, const math::Vector* offset);
		void SetTexCoords(int vertex, const math::Vector2* offset, int set);
		// 0x10730590 / 0x107305D0 / 0x10730610 / 0x10730650: add to the offset of a vertex
		void AddPosition(int vertex, const math::Vector* offset);
		void AddNormal(int vertex, const math::Vector* offset);
		void AddUnknown18(int vertex, const math::Vector* offset);
		void AddTangent(int vertex, const math::Vector* offset);
		// 0x1072EA80 / 0x1072EA90: the offsets of a texture coordinate set and of a colour set
		math::Vector2* GetTexCoordOffsets(int set);
		ColourOffset* GetColourOffsets(int set);
		// 0x1073F100 / 0x1073F150
		void BlendTexCoords(int vertex, const math::Vector2* target, int set, float weight);
		void BlendColour(int vertex, const ColourOffset* target, int set, float weight);

		unsigned int flags;
		int count;
		math::Vector* positionOffsets;
		math::Vector* normalOffsets;
		math::Vector* unknown18;
		math::Vector* tangentOffsets;
		math::Vector2* texCoordOffsets[4];
		ColourOffset* colourOffsets[2];
	};

	class Expression;
	class ExpressionGroup;
	class dxVertexDeclaration;
	class dxIndexBufferState;
	struct IndexBufferDescription;
	class VertexAnimKeyFrameList;
	struct VertexBufferDescription;

	class VertexOffsetExpressionMixer : public Entity
	{
	public:
		// 0x10731AA0
		virtual ~VertexOffsetExpressionMixer();
		// 0x107316F0: recomputes the mix when it changed
		void Update();
		// 0x10730AF0 / 0x10730B00 / 0x10730B20 / 0x10730C50: the number of weights, one weight (setting it marks the mix as
		// changed), the weight of an expression and all of them set to zero
		int GetWeightCount();
		void SetWeight(int index, float weight);
		float GetWeight(int index);
		void ClearWeights();
		// 0x10731700: prepares the expression and mixes the state into it
		void Apply(VertexOffsetList* expression, VertexAnimKeyFrameList* state);
		// 0x10731630
		void Mix(VertexOffsetList* expression, VertexAnimKeyFrameList* state);
		// 0x10730C80: finds, for the weight of every expression, the two keys it lies between and how much of each
		void UpdateMixEntries();
		// 0x107315F0: adds the target of the key at index of the expression, scaled by weight, to the offsets (when the
		// weight is not near zero)
		static void MixTarget(Expression* expression, int index, float weight, VertexOffsetList* offsets, VertexAnimKeyFrameList* state);

		// A reference to a reference counted object that is let go of with the owner
		template<class T> struct OwnedReference
		{
			~OwnedReference()
			{
				if (pointer != 0)
				{
					T* object = pointer;
					pointer = 0;
					object->Release();
				}
			}
			operator T*() const
			{
				return pointer;
			}
			T* operator->() const
			{
				return pointer;
			}

			T* pointer;
		};

		// The expressions the weights are for, one weight for each of them (+0x14, to +0x18), the weights the last
		// mix used (+0x20, to +0x24; entries of 0x18 bytes) and whether the weights changed since
		OwnedReference<ExpressionGroup> mExpressions;
		// The weights (a growing array of floats: begin, end, end of the storage)
		struct WeightArray
		{
			~WeightArray()
			{
				if (begin != 0)
				{
					delete[] begin;
				}
			}
			int Size()
			{
				return end - begin;
			}

			float* begin;
			float* end;
			float* capacity;
		} mWeights;
		// What the mix takes from an expression: the key it starts at, and either only that key (with its scale) or the
		// key behind it too (with the shares of both)
		struct MixEntry
		{
			bool blended;
			int first;
			int second;
			float firstShare;
			float secondShare;
			float scale;
		};
		// The weights the last mix used (entries of 0x18 bytes: begin, end, end of the storage)
		struct MixArray
		{
			~MixArray()
			{
				if (begin != 0)
				{
					delete[] begin;
				}
			}

			MixEntry* begin;
			MixEntry* end;
			MixEntry* capacity;
		} mMixEntries;
		bool mChanged;

	public:
		int Unknown10730B30();
		int Unknown10730B50();
	};

	// RTTI: pure3d::ExpressionPose (base RefCounted, vftable 0x10E5D340): the weight of every expression of a face,
	// with a flag for the ones that changed since they were last handed to a mixer
	class ExpressionPose : public RefCounted
	{
	public:
		struct Weight
		{
			float weight;
			bool changed;
		};

		// 0x10731BE0
		virtual ~ExpressionPose();
		// 0x10730C10: gives the mixer (a VertexOffsetExpressionMixer) the weights that changed
		void Unknown10730C10(void* target);
		// 0x10730BA0: all weights zero and unchanged
		void Clear();
		// 0x10730BC0 / 0x10730BF0: the number of weights and the weight of an expression
		int GetWeightCount();
		float GetWeight(int index);
		// 0x10730BD0
		void SetWeight(int index, float newWeight);
		// 0x10730C00
		bool GetChanged(int index);

		// The weights (begin and end; the storage goes back with the array)
		struct WeightArray
		{
			~WeightArray()
			{
				end = begin;
				if (begin != 0)
				{
					delete[] begin;
				}
			}

			Weight* begin;
			Weight* end;
		} mArray;
	};

	// RTTI: pure3d::VertexDeformRegion (base RefCounted, 4 slots; 0x68 bytes with the part the deformations that derive from it
	// add): the region of a mesh a deformation moves vertices in
	class Mesh;

	class VertexDeformRegion : public RefCounted
	{
	public:
		// 0x1072EB40; the destructor is 0x1072F0D0 and the scalar deleting destructor 0x1072F880
		VertexDeformRegion();
		virtual ~VertexDeformRegion();
		// Slot 3: pure
		virtual void Deform(float* weights, const math::Matrix* transform) = 0;
		// 0x1072F0F0: takes a reference to the mesh the region deforms
		void SetMesh(Mesh* mesh);
		// 0x1072EB70: sets the vector at +0x1C (name guess)
		void SetUnknown1C(const math::Vector* value);
		// 0x1072EB90: takes the position of a matrix and keeps its inverse
		void SetTransform(const math::Matrix& transform);

		Mesh* mMesh;
		bool mChanged;
		unsigned char unknownD[3];
		// The position the region is at, the vector at +0x1C and the inverse of the region's matrix
		math::Vector mPosition;
		math::Vector unknown1C;
		unsigned char mInverse[0x40];

	public:
		unsigned char Unknown1072EB60();
	};

	struct JointChannels;

	// Bases in the RTTI: BlendFrameController, AnimationFrameController
	class PoseAnimationController : public BlendFrameController
	{
	public:
		// 0x10732120 (0x168 bytes)
		PoseAnimationController();
		// 0x10732F60; the scalar deleting destructor is 0x107343B0
		virtual ~PoseAnimationController();

		// Slots 3 (0x10734490), 4 (0x10733040), 10 (0x10733080), 22 (0x10732FD0), 24 (0x10732180: a pose animation), 26
		// (0x10733270), 27 (0x107332D0), 29 (0x10732170) and the clone (0x10734460) are the controller's own
		virtual void SetTarget(Entity* target);
		virtual void Advance(float dt, bool update);
		virtual void SetFrame(float frame);
		virtual void SetAnimation(Animation* animation, float a, float b);
		virtual bool IsSupported(Animation* animation);
		virtual void Unknown26();
		virtual void Unknown27();
		virtual bool Unknown29();
		virtual PoseAnimationController* Clone();

		// 0x10732320: lays the animation's joint values over the pose with the given weight. The root joint gets
		// the change of its channels since previousTime (the root motion), the other joints the values at time; the
		// weight 1 replaces the pose's values, the weight 0 keeps them. previousTime becomes time.
		void Apply(int unknown, float time, float weight, JointChannels* channels, float* previousTime);

		// 0x107321B0 / 0x107330A0: the pose the controller drives / takes the pose to drive
		Pose* GetPose();
		void SetPose(Pose* pose);

		// 0x107321C0: the number at +0x114, kept between 0 and 1 (name guess)
		void SetUnknown114(float value);
		// 0x10732200 / 0x10732210: the partition of the skeleton the controller drives, and the one of that name (the
		// skeleton's own lookup when the pose has no such partition)
		void SetPartition(Skeleton::Partition* partition);
		void SetPartition(const core::Name<core::CaseSensitiveKey>& name);
		// 0x10732DB0: finds the channels of every joint of the pose in each animation, when an animation or the pose
		// changed (name guess)
		void FindChannels();
		// 0x10732250: sets the time of every joint of the partition of that name in the times of an animation
		void SetPartitionFrameTime(const core::Name<core::CaseSensitiveKey>& name, float time, int animation);
		// 0x10734460's clone runs the copy constructor 0x107343D0
		PoseAnimationController(const PoseAnimationController& other);
		// 0x10732D40: takes the frame times of the animations for the pose's joints (when mUseFrameTimes)
		void UpdateFrameTimes();

		unsigned char unknown10C[4];
		Pose* mPose;
		float unknown114;
		// How many joints the channel and frame time arrays have room for, and the channels of the joints for each of
		// the five animations (one block, the animation's joints one after the other)
		unsigned int mJointCapacity;
		JointChannels* mChannels[5];
		// The time each animation was last applied at, for the root motion of the next application (name guess)
		float mPreviousTimes[5];
		bool mAnimationChanged;
		bool mUseFrameTimes;
		unsigned char unknown146[2];
		// The time of every joint, for each of the five animations
		float* mFrameTimes[5];
		bool mAnimatesRoot;
		unsigned char unknown15D[3];
		// The partition of the skeleton the controller drives (the root partition when it names none)
		Skeleton::Partition* mInfo;
		unsigned char unknown164[4];
	};

	class MeshState;
	class Primitive;

	// The regions a controller follows: room for 16 pointers and the end of the used ones (name guess)
	struct VertexDeformRegionList
	{
		VertexDeformRegionList() : end(items)
		{
		}
		bool IsFull()
		{
			return end - items == 16;
		}
		void PushBack(VertexDeformRegion* region)
		{
			if (!IsFull())
			{
				VertexDeformRegion** item = end++;
				if (item != 0)
				{
					*item = region;
				}
			}
		}

		VertexDeformRegion* items[16];
		VertexDeformRegion** end;
	};

	// RTTI: pure3d::VertexEllipseRegionDeformation (base VertexDeformRegion, 4 slots): the region is an ellipsoid whose
	// semi-axes are the vector at +0x1C
	class VertexEllipseRegionDeformation : public VertexDeformRegion
	{
	public:
		// 0x1072F110; the destructor is 0x1072F120 and the scalar deleting destructor 0x1072F8A0
		VertexEllipseRegionDeformation();
		virtual ~VertexEllipseRegionDeformation();
		// Slot 3 (0x1072F980): adds how deep into the region each vertex of the mesh lies to the weights
		virtual void Deform(float* weights, const math::Matrix* transform);
	};

	// RTTI: pure3d::VertexRegionAnimController (29 slots; bases SimpleFrameController, AnimationFrameController,
	// FrameController): the controller that follows a vertex region. Its slots 24 - 28 are its own.
	class VertexRegionAnimController : public SimpleFrameController
	{
	public:
		// 0x10730270: a controller without regions; 0x107302C0: a copy of another controller; 0x107303F0: the destructor
		VertexRegionAnimController();
		VertexRegionAnimController(const VertexRegionAnimController& other);
		virtual ~VertexRegionAnimController();

		// Slot 3 (0x1072EC20: nothing), slots 24 (0x1072EBE0) and 25 (0x1072EBD0)
		virtual void SetTarget(Entity* target);
		// Slot 5 (0x10730490)
		virtual void Unknown5();
		virtual bool IsSupported(Animation* animation);
		virtual bool Unknown25();
		// 0x10730460: a new controller of the same kind (0xE0 bytes)
		virtual VertexRegionAnimController* Clone();
		virtual void Unknown27();
		virtual void Unknown28();

		// 0x1072F8C0
		void SetRegion(VertexDeformRegion* region);
		// 0x1072ED10: the region's transform (+0x98, kept inverted)
		void SetTransform(const math::Matrix& transform);
		// 0x1072F130: takes a reference to the key frames at +0x84
		void SetKeyFrames(VertexAnimKeyFrameList* keyFrames);
		// 0x1072EC30: makes the controller follow the state's mesh
		void SetMeshState(MeshState* state);
		// 0x1072ED30: the byte at +0xD8 (a mesh state's controller of this kind answers whether it is moving)
		bool GetUnknownD8();
		// 0x1072F510: recomputes the weights of the regions when something changed; false when nothing is to be done
		bool UpdateWeights();
		// 0x1072F150 / 0x1072FF40 / 0x1072FB20: the key frame steps of the update (name guesses)
		void SetFromKey(int key, bool first);
		void SetToKey(int key, unsigned int mode);
		void ApplyKeys();

		// The regions the controller follows (up to 16, +0x40 to the end pointer at +0x80), the key frames, the primitive
		// and the state it follows with its expression, the offsets it writes for the expression's vertices, the
		// region's transform (+0x98, 0x40 bytes) and whether anything changed since the last update
		VertexDeformRegionList mRegions;
		VertexAnimKeyFrameList* mKeyFrames;
		Primitive* mPrimitive;
		MeshState* mMeshState;
		VertexOffsetList* mExpression;
		float* mOffsets;
		unsigned char unknown98[0x40];
		bool mChanged;
		unsigned char unknownD9[7];
	};

	// RTTI: pure3d::VertexAnimController (29 slots, the same bases)
	class VertexAnimController : public SimpleFrameController
	{
	public:
		// 0x1073E300: a controller without key frames; 0x1073E3F0: a copy of another controller; 0x1073E450: the destructor
		VertexAnimController();
		VertexAnimController(const VertexAnimController& other);
		virtual ~VertexAnimController();

		// Slot 3 (0x1073E380: nothing), slots 24 (0x1073E350) and 25 (0x1073E340)
		virtual void SetTarget(Entity* target);
		// Slot 5 (0x1073EC70)
		virtual void Unknown5();
		virtual bool IsSupported(Animation* animation);
		virtual bool Unknown25();
		// 0x1073E470: a new controller of the same kind (0x58 bytes)
		virtual VertexAnimController* Clone();
		// Slots 27 and 28 (0x1073E3D0, 0x1073E3E0): go to the first and to the last frame of the range
		virtual void Unknown27();
		virtual void Unknown28();

		// 0x1073E490: takes a reference to the key frames at +0x40
		void SetKeyFrames(VertexAnimKeyFrameList* keyFrames);
		// 0x1073E390: makes the controller follow the state's mesh
		void SetMeshState(MeshState* state);
		// 0x1073E3C0: the byte at +0x50 (name guess)
		bool GetUnknown50();
		// 0x1073E4B0 / 0x1073E850: the key frame steps of the update (name guesses)
		void SetFromKey(int key, bool first);
		void SetToKey(int key, float weight, unsigned int mode);

		// The key frames (+0x40), the primitive and the state it follows (+0x44, +0x48) with its expression, whether the
		// frame changed since the last update and the frame it showed
		VertexAnimKeyFrameList* mKeyFrames;
		Primitive* mPrimitive;
		MeshState* mMeshState;
		VertexOffsetList* mExpression;
		bool mChanged;
		unsigned char unknown51[3];
		float mLastFrame;
	};

	// RTTI: pure3d::ShaderAnimationController (27 slots, bases SimpleFrameController, AnimationFrameController,
	// FrameController): the controller that animates a mesh's shader (only its type is used here)
	class ShaderAnimationController : public SimpleFrameController
	{
	public:
		// 0x1072E570: a controller without a shader; 0x1072E9B0: a copy of another controller; 0x1072E5F0: the destructor
		ShaderAnimationController();
		ShaderAnimationController(const ShaderAnimationController& other);
		virtual ~ShaderAnimationController();

		// Slot 3 (0x1072EA10: takes the target if it is a shader), slots 24 (0x1072E5A0) and 25 (0x1072E590); slot 26
		// makes a new controller (0x1072E9F0, 0x48 bytes)
		virtual void SetTarget(Entity* target);
		// Slot 5 (0x1072E630): applies the animated values to the shader
		virtual void Unknown5();
		virtual bool IsSupported(Animation* animation);
		virtual bool Unknown25();
		virtual ShaderAnimationController* Clone();

		// 0x1072E5E0
		Shader* GetShader();

		// The shader the controller sets the animated values of
		Shader* mShader;
		unsigned char unknown44[4];
	};

	class Drawable;
	class BoolChannel;

	// RTTI: pure3d::ExpressionAnimationController (27 slots, vftable 0x10E5D5D4, 0x50 bytes; bases
	// SimpleFrameController, AnimationFrameController, FrameController): plays the weights of the expressions of a
	// face animation into a mixer
	class ExpressionAnimationController : public SimpleFrameController
	{
	public:
		// 0x107344F0: a controller without a mixer; 0x10734750: a copy of another controller (it takes the same mixer);
		// 0x10734580: the destructor
		ExpressionAnimationController();
		ExpressionAnimationController(const ExpressionAnimationController& other);
		virtual ~ExpressionAnimationController();

		// Slot 3 (0x10734520: nothing), slot 5 (0x10734690: the weights of the animation's expressions at the
		// current frame), slots 24 (0x107345B0: an expression animation whose expressions the mixer's group has) and
		// 25 (0x10734510), slot 26 (0x10734790)
		virtual void SetTarget(Entity* target);
		virtual void Unknown5();
		virtual bool IsSupported(Animation* animation);
		virtual bool Unknown25();
		virtual ExpressionAnimationController* Clone();

		// 0x10734540: sets all the weights to zero
		void ClearWeights();
		// 0x10734530 / 0x10734620: the mixer the weights go to; setting it makes the weights for its expressions
		VertexOffsetExpressionMixer* GetMixer();
		void SetMixer(VertexOffsetExpressionMixer* mixer);

		VertexOffsetExpressionMixer* mMixer;
		int mWeightCount;
		float* mWeights;
		unsigned char unknown4C[4];

	public:
		int Unknown10734570();
	};

	// RTTI: pure3d::CompDrawVisibilityAnimationController (27 slots, vftable 0x10E5D744, 0x60 bytes; the same
	// bases): shows and hides the segments of a drawable by the visibility channels of the animation
	class CompDrawVisibilityAnimationController : public SimpleFrameController
	{
	public:
		// 0x10734A20: a controller without a drawable; 0x10734BF0: a copy of another controller (it takes the same
		// drawable); 0x10734A50: the destructor
		CompDrawVisibilityAnimationController();
		CompDrawVisibilityAnimationController(const CompDrawVisibilityAnimationController& other);
		virtual ~CompDrawVisibilityAnimationController();

		// Slot 3 (0x10734C50), slot 5 (0x107348B0: the segments' visibility at the current frame), slots 24 (0x107347C0)
		// and 25 (0x107347B0), slot 26 (0x10734C30)
		virtual void SetTarget(Entity* target);
		virtual void Unknown5();
		virtual bool IsSupported(Animation* animation);
		virtual bool Unknown25();
		virtual CompDrawVisibilityAnimationController* Clone();
		// Slot 22 (0x10734BB0): the animation and the lookup of its segments and channels
		virtual void SetAnimation(Animation* animation, float a, float b);

		// 0x107347F0 / 0x10734BE0: the drawable whose segments the controller shows and hides
		Drawable* GetDrawable();
		void SetDrawable(Drawable* drawable);
		// 0x10734AD0: finds the segment and the visibility channel of every group of the animation
		void FindChannels();

		// An array that goes back with its owner: begin and end of the elements
		template<class T> struct OwnedArray
		{
			OwnedArray() : begin(0), end(0)
			{
			}
			~OwnedArray()
			{
				if (begin != 0)
				{
					delete[] begin;
				}
			}
			T& operator[](int index)
			{
				return begin[index];
			}
			void Clear()
			{
				if (begin != 0)
				{
					delete[] begin;
				}
				begin = 0;
				end = 0;
			}
			// Makes room for count elements, all set to the value; false when there is none (a copy for each element
			// type: 0x106E1950 for the segment numbers, 0x107349C0 for the channels)
			bool Allocate(unsigned int count, const T* value);

			T* begin;
			T* end;
		};

		Drawable* mDrawable;
		// One visibility channel and one segment number for each group of the animation
		OwnedArray<BoolChannel*> mChannels;
		unsigned char unknown4C[4];
		OwnedArray<unsigned short> mSegments;
		unsigned char unknown58[8];
	};

	// What a primitive fills the device's draw data with: the object at DrawablePart::batch (+0xA0). The engine's
	// type runs to the part's render bits, so it covers the world matrix and the block after it that drawable.h
	// names separately; only the fields a primitive's FillBatch writes are named here.
	struct PrimBatch
	{
		int unknown0;
		int sortKey;
		unsigned char unknown8[0x20];
		int unknown28;
		unsigned char unknown2C[0x44];
		unsigned short unknown70;
		unsigned short unknown72;
		int unknown74;
		int unknown78;
		int unknown7C;
		int unknown80;
		// Set by a skin's FillBatch: whether the state had a second pose to blend in
		bool unknown84;
	};

	// The groups a mesh or a state keeps (the two share the call the primitives make into them; the name is a guess)
	class PrimGroupList
	{
	public:
		// 0x106268B0: prepares the batch before the groups go into it
		void PrepareBatch(PrimBatch* batch);
		// 0x10625910: puts the group (or nothing) into the batch and answers the group that went in
		PrimGroupList* AddGroup(PrimBatch* batch, PrimGroupList* group);
	};

	// The word a primitive keeps its flags in (+0xC, the engine's PartAnimationFlags); the setter below is the copy of
	// it that the primitives' unit holds (0x102CC900; it calls 0x102CC2A0 to set and 0x102CC2C0 to clear the bit)
	struct PrimitiveFlagWord
	{
		void SetBit(int bit, bool on);
		// 0x10433DA0 (another unit's copy)
		bool Test(int bit);
		// 0x102CC2A0 / 0x102CC2C0: set / clear the bit in the word (name guess)
		void Unknown102CC2A0(int bit);
		void Unknown102CC2C0(int bit);

		int bits;
	};

	// A primitive's flags (+0xC) and type (+0x14); slot 5 is its bounding box
	class Primitive : public LockableRefCounted
	{
	public:
		// 0x106F2F20: the type is what the primitive is drawn as (0x4000 for the gpu skin)
		explicit Primitive(unsigned int newType);
		// 0x106F2F60: a primitive of the same kind (the shader and the flags are taken over)
		Primitive(const Primitive& other);
		virtual ~Primitive();
		// Draws the primitive in the state of a part with the shader of that name
		virtual void Draw(const core::Name<core::CaseInsensitiveKey32>* shader, PrimitiveState* state,
			const math::Matrix* world, const PrimStreamParameters* parameters, PartBinding* binding);
		// Prepares the primitive to be drawn with a shader (the bullet tracer's ribbons pass theirs)
		virtual void Unknown4(Shader* shader);
		virtual void GetBoundingBox(math::AABB* box);
		// The centre of the primitive's bounding sphere
		virtual void GetCentre(math::Vector* centre);
		// Fills the batch of a part (see DrawablePart::UpdateBatch); the last argument is cleared when the batch
		// is not drawable as it is
		virtual bool FillBatch(void* batch, PrimitiveState* state, bool* unknown);
		// Slots 8 - 10 (the skins override two of them): the base answers 0, -1 and nothing (the vftable holds the
		// incremental link thunks 0x1001D6DD, 0x10001401 and 0x1001A1A9)
		virtual int Unknown8();
		virtual int GetUnknown9();
		virtual void SetUnknown10(int value);

		// The flags the drawable copies into its parts' render bits (meanings unknown)
		bool GetFlag3() const
		{
			return flag3;
		}
		bool GetFlag4() const
		{
			return flag4;
		}
		bool GetFlag5() const
		{
			return flag5;
		}
		bool GetFlag8() const
		{
			return flag8;
		}

		union
		{
			struct
			{
				unsigned int flag0 : 1;
				unsigned int flag1 : 1;
				unsigned int flag2 : 1;
				unsigned int flag3 : 1;
				unsigned int flag4 : 1;
				unsigned int flag5 : 1;
				unsigned int flag6 : 1;
				unsigned int flag7 : 1;
				unsigned int flag8 : 1;
				unsigned int flags9 : 23;
			};
			PrimitiveFlagWord flagWord;
		};
		unsigned int unknown10;
		int type;
		void* unknown18;
	};

	// Slot 4 advances the state by a time step, slot 7 is its bounding box
	class PrimitiveState : public RefCounted
	{
	public:
		// 0x106F2E20: a state of the primitive; 0x106F2E70: a copy of a state (the primitive and the binding source are
		// shared); 0x106F2ED0: the destructor
		explicit PrimitiveState(Primitive* newPrimitive);
		PrimitiveState(const PrimitiveState& other);
		virtual ~PrimitiveState();
		// SkinState's override makes another state of the same kind (skin.cpp)
		virtual PrimitiveState* Unknown3();
		virtual void Update(float dt);
		virtual void Unknown5();
		virtual bool Unknown6();
		virtual void GetBoundingBox(math::AABB* box);
		virtual void Unknown8(void* source);
		// Called for every part drawn in a shadow pass
		virtual void Unknown9();

		// 0x106F2DE0
		Primitive* GetPrimitive();
		// The state's own binding source, else its primitive's
		void* GetBindingSource()
		{
			if (unknownC)
			{
				return unknownC;
			}
			return primitive->unknown18;
		}
		// 0x106F2F00
		void Unknown106F2F00(int value);

		// 0x107E8030 is an out-of-line copy (unknown types read as 0x1000000)
		int GetType() const
		{
			if (primitive)
			{
				return primitive->type;
			}
			return 0x1000000;
		}

		Primitive* primitive;
		void* unknownC;
	};

	// What a state keeps past the fields above (the mesh and skin loaders walk its group table). The engine's own
	// PrimitiveState declares those members; inserting them here would move every member of the classes derived
	// from it in this header, so the loaders read the same object through this view instead.
	struct PartStateView
	{
		unsigned char unknown0[0x30];
		// The groups the state was made with, and which of them the part draws
		PrimGroupList* groups[2];
		int unknown38;
	};

	// A mesh: the primitive groups its geometry is cut into (slot 3 draws it, slot 7 fills the part's batch).
	class Mesh : public Primitive
	{
	public:
		// 0x10707E90 (0x17C bytes): a mesh of the vertex streams of the first description; the second one is the
		// streams its states keep (none for a mesh without a state), the last argument the prim group's word at +0xC
		Mesh(const ShaderParameters* parameters, const ShaderParameters* stateParameters,
			const IndexBufferDescription* indices, int unknown);
		// 0x10707840
		virtual ~Mesh();
		virtual void Draw(const core::Name<core::CaseInsensitiveKey32>* shader, PrimitiveState* state,
			const math::Matrix* world, const PrimStreamParameters* parameters, PartBinding* binding);
		virtual void Unknown4(Shader* shader);
		virtual void GetBoundingBox(math::AABB* box);
		virtual void GetCentre(math::Vector* centre);
		virtual bool FillBatch(void* batch, PrimitiveState* state, bool* unknown);
		virtual int GetUnknown9();
		virtual void SetUnknown10(int value);
		// Slots 11 - 14 are the mesh's own: the first two set a flag byte (+0x174 / +0x175) and refresh the mesh
		// (0x10708010 / 0x10708030)
		virtual void SetFlag174(bool value);
		virtual void SetFlag175(bool value);
		// Slots 13 and 14: the bounds the mesh chunk gives (the loader reads them into a box and a sphere)
		virtual void SetBoundingBox(const math::AABB& box);
		virtual void SetBoundingSphere(const math::Sphere& sphere);

		// 0x10707460: the word at +0x148 (its bit 29 is read by the deform shader's modifier)
		unsigned int GetUnknown148() const;
		// 0x107074A0 / 0x107074C0: let go of the locked vertices and indices; 0x107074D0: whether the word at +0x140
		// is set; 0x107074B0: does nothing (names guessed)
		void UnlockVertices();
		void UnlockIndices();
		// 0x10707470 / 0x10707490: lock the vertices and the indices; 0x107078E0: describes the streams the mesh's
		// states keep into a lock (names guessed)
		void LockVertices(dxVertexDeclaration* lock);
		void LockIndices(dxIndexBufferState* lock);
		void DescribeStateVertices(dxVertexDeclaration* lock);
		bool HasUnknown140();
		void Unknown107074B0();

		// The word the batch carries (the kind of primitive; only its low half is copied), then the vertex buffer and
		// the index buffer the groups live in (their types are the device's, the primitives' draw and batch code
		// reach them through PrimGroupList)
		unsigned int unknown1C;
		union
		{
			PrimGroupList* unknown20;
			dxVertexBuffer* vertexBuffer;
		};
		union
		{
			PrimGroupList* unknown24;
			dxIndexBuffer* indexBuffer;
		};
		// The streams the mesh's states keep (0x10707B00 copies it); the loader fills the vertices behind the pointer
		// at +0x140 (a new[] block of unknown144 bytes)
		ShaderParameters stateParameters;
		void* unknown140;
		int unknown144;
		// The format word of the first description (bit 4: +0x1000: bits 6 and 7 of the flags)
		unsigned int unknown148;
		math::AABB bounds;
		math::Sphere sphere;
		bool unknown174;
		bool unknown175;
		int unknown178;

	private:
		// 0x10707BB0: takes the primitive's flags from the shader's (name guess)
		void SetFlagsFromShader();

	public:
		int Unknown10707450();
	};

	// Particle system parameter names (globals of the particle module at 0x1127F0B8 - 0x1127F338; set up from
	// strings this unit does not see, hence the address names)
	// 0x1127F0B8, 0x1127F144, 0x1127F158, 0x1127F15C, 0x1127F188, 0x1127F1CC, 0x1127F208, 0x1127F20C
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F0B8;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F144;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F158;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F15C;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F188;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F1CC;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F208;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F20C;
	// 0x1127F214, 0x1127F218, 0x1127F284, 0x1127F2AC, 0x1127F2BC, 0x1127F2C8, 0x1127F2DC, 0x1127F330
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F214;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F218;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F284;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F2AC;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F2BC;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F2C8;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F2DC;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F330;
	// 0x1127F338, 0x1127F138, 0x1127F164, 0x1127F204, 0x1127F210, 0x1127F254, 0x1127F29C, 0x1127F2B8
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F338;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F138;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F164;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F204;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F210;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F254;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F29C;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F2B8;
	// 0x1127F2D8, 0x1127F314, 0x1127F320
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F2D8;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F314;
	extern core::Name<core::CaseInsensitiveKey32> gParticleKey1127F320;

	class PrimitiveState;

	// A named parameter of the particle module: the name it is found by, the number the particle systems use it with and
	// a second number (names guessed)
	struct ParticleParameter
	{
		core::Name<core::CaseInsensitiveKey32> name;
		unsigned int unknown4;
		unsigned int index;
		unsigned int unknownC;
	};

	// An entry of the particle module: a kind of particle task, found by its name (names guessed)
	struct ParticleEntry
	{
		unsigned char unknown0[0x18];
		core::Name<core::CaseInsensitiveKey32> name;
		unsigned int unknown1C;
		int number;
	};

	// A state the particle module keeps and whether it has been released (8 bytes)
	struct ParticleStateRecord
	{
		// 0x106EDA00
		explicit ParticleStateRecord(PrimitiveState* newState);

		PrimitiveState* state;
		bool released;
		unsigned char unknown5[3];
	};

	// The particle module (0x106EDA80 returns the global at 0x1127EE4C; names guessed)
	class ParticleTaskManager;

	class ParticleManager
	{
	public:
		// 0x106EE860: releases what the module keeps for a particle system state
		void ReleaseState(PrimitiveState* state);
		// 0x106EE570: prepares the module's frame (called when a frame opens)
		void Unknown106EE570();
		// 0x106EE790: the index of the entry of that name (-1 when there is none); 0x106EE7E0: the number a kind of entry
		// has (names guessed)
		int FindEntry(const core::Name<core::CaseInsensitiveKey32>& name);
		int GetEntryNumber(int index);
		// 0x106EF970: registers a state with the module
		void RegisterState(PrimitiveState* state);
		// 0x106EE6E0: the index of a parameter; 0x106EE730: its second number (-1 for none; name guess)
		unsigned int FindParameter(const core::Name<core::CaseInsensitiveKey32>& name);
		unsigned int FindParameterUnknownC(const core::Name<core::CaseInsensitiveKey32>& name);
		// 0x106EE780: how many entries there are (name guess)
		unsigned int GetEntryCount();
		// 0x106EECB0: the most parts a particle drawable may have
		unsigned int GetMaxParts();
		// 0x106EDBC0: stores the float at +0x19C
		void SetUnknown19C(float value);
		// 0x106EDC90 / 0x106EDCA0
		bool HasUnknown1A0();
		unsigned __int64 GetUnknown1B0();
		// 0x106EDA30: lets go of the surfaces it holds before the device is reset (called by the default pool)
		void Unknown106EDA30();
		// 0x106EE500: hands the buffers over again after the device came back (called by the default pool)
		void Unknown106EE500();
		// 0x106EEC50: the multisample mode the surfaces are made with, from the display's sample count
		void Unknown106EEC50(int samples);
		// 0x106EDCD0: starts the query of the current frame; 0x106EDCF0: ends it, marks it started and keeps what its
		// result is scaled by (names guessed)
		void StartQuery();
		void StopQuery(float scale);
		// 0x106EDC20: the value at +0x1A0 and the budget of the surfaces that goes with it (name guess)
		void SetUnknown1A0(int value);

		// 0x106EDAB0 / 0x106EDAA0, 0x106EDB20 / 0x106EDB30, 0x106EDAC0, 0x106EDB40, 0x106EDBE0: the flags at +0x184,
		// +0x198 (cleared), +0x199 (set when the argument is clear) and +0x19A, and the float at +0x19C (names guessed)
		bool GetUnknown184();
		void SetUnknown184(bool value);
		bool GetUnknown198();
		void ClearUnknown198();
		void SetUnknown199(bool value);
		void SetUnknown19A(bool value);
		float GetUnknown19C();
		// 0x106EDBF0 / 0x106EDC10 / 0x106EDC80: the value at +0x1A0 is put away at +0x1A4 (and reset to -1) and taken back
		void PushUnknown1A0();
		void PopUnknown1A0();
		int GetUnknown1A0();
		// 0x106EDCB0, 0x106EDD50 / 0x106EDD60, 0x106EDD80 / 0x106EDD90
		void SetUnknown1B0(unsigned __int64 value);
		float GetUnknown1BC();
		void SetUnknown1BC(float value);
		float GetUnknown1B8();
		void SetUnknown1B8(float value);

		// 0x106F2830 (the module is made by 0x106F2D00); 0x106F2AD0
		ParticleManager();
		~ParticleManager();

		ParticleParameter** parameters;
		ParticleParameter** parametersEnd;
		unsigned char unknown8[8];
		ParticleEntry** entries;
		ParticleEntry** entriesEnd;
		unsigned char unknown18[0x48];
		container::ArrayDynamicHeap<ParticleStateRecord> states;
		unsigned char unknown70[0x114];
		bool unknown184;
		unsigned char unknown185[3];
		unsigned char unknown188[8];
		unsigned char unknown190[4];
		// The tasks the particle systems update in
		ParticleTaskManager* taskManager;
		bool unknown198;
		bool unknown199;
		bool unknown19A;
		unsigned char unknown19B;
		float unknown19C;
		int unknown1A0;
		int unknown1A4;
		unsigned __int64 unknown1A8;
		unsigned __int64 unknown1B0;
		float unknown1B8;
		float unknown1BC;
		int unknown1C0;
		// The two queries the module times its drawing with, whether each has been started and what its result is
		// scaled by (names guessed)
		IDirect3DQuery9* queries[2];
		bool queryStarted[2];
		unsigned char unknown1CE[2];
		float queryScale[2];
		unsigned char unknown1D8[8];
		int unknown1E0;
	};
	// 0x106EDA80
	ParticleManager* GetParticleManager();

	class ParticleGenerator;
	class ParticlePointGenerator;
	class ParticlePlaneGenerator;
	class ParticleSphereGenerator;
	class ParticleGridGenerator;
	class ParticleMeshGenerator;

	// The room of a list of indices (68 of them, aligned for the vector unit)
	struct __declspec(align(16)) ParticleIndexStorage
	{
		unsigned int words[68];
	};

	// A list of indices that keeps room for 68 of them inside itself (0x120 bytes: begin, end and capacity pointers, a
	// word and the storage; the name is a guess)
	class ParticleIndexList
	{
	public:
		// 0x107462C0 (the room is copied from an uninitialised object), 0x107462F0 (forgets the indices and gives back
		// room that is not the list's own), 0x10742610 (makes room for that many; false when there is none)
		ParticleIndexList();
		~ParticleIndexList();
		bool Reserve(int count);

		// Appends the index when there is room
		void PushBack(const unsigned int& value)
		{
			if (end < capacity)
			{
				unsigned int* p = end;
				end = p + 1;
				if (p != 0)
				{
					*p = value;
				}
			}
		}

		void Clear()
		{
			end = begin;
		}

		unsigned int* begin;
		unsigned int* end;
		unsigned int* capacity;
		int unknownC;
		ParticleIndexStorage storage;
	};

	class ParticleGenerator : public Entity
	{
	public:
		// 0x10746330 (the first argument makes the generator's data, the second is the most particles it keeps),
		// 0x10746560 (a copy), 0x10746800 (a copy with its own most particles), 0x10746AA0
		ParticleGenerator(unsigned int dataArgument, int maxParticles);
		ParticleGenerator(const ParticleGenerator& other);
		ParticleGenerator(const ParticleGenerator& other, int maxParticles);
		virtual ~ParticleGenerator();
		// 0x10740500 / 0x10740510: the generators come from the particle code's own allocator
		static void* operator new(unsigned int size);
		static void operator delete(void* pointer);

		// Slot 3: always true in the generators; slots 4 / 5: a copy (with its own most particles)
		virtual bool Unknown3() = 0;
		virtual ParticleGenerator* Unknown4(int maxParticles) = 0;
		virtual ParticleGenerator* Unknown5() = 0;
		// Slot 6: takes the values of the shape's channels at the time (the generators that have some), then
		// Unknown10741120
		virtual void Unknown6(float time);
		virtual void Unknown7();
		// Slot 8 (0x10740450): sets the attribute arrays to their starting values
		virtual void Unknown8();
		// Advances the generator by the update data
		virtual void Update(ParticleUpdateData* data);
		// Makes the particles of the update data; unknownE4 of the state is the second argument
		virtual void Generate(ParticleUpdateData* data, void* unknownE4);

		// 0x10741120: advances the generator's own animation to the time (291 bytes)
		void Unknown10741120(float time);
		// 0x10740460: the emitter transform, handed on to the generator
		void SetTransform(const math::Matrix& newTransform);
		// 0x10742720: forgets the particles it made (name guess; all the indices become free, in descending order)
		void Unknown10742720();
		// 0x10741080: whether the two counts at +0x2F4 / +0x2F8 differ (name guess)
		bool Unknown10741080();
		// 0x10740E50: the generator's current transform
		void GetUnknown10740E50(math::Matrix* out);
		// 0x107404B0
		void Unknown107404B0(float value);
		// 0x10740490, 0x10740520, 0x10740540
		void SetUnknown254(float value);
		void SetUnknown260(float value);
		void SetUnknown264(float value);
		// 0x10740410: takes the first positive value (rounded up) once
		void Unknown10740410(float value);
		// 0x10740730
		void Unknown10740730();
		// 0x10741730, 0x10741850, 0x10741CE0, 0x10741990, 0x10741250: set a parameter (named by key) of the
		// generator; the meaning of type (0 or 2) is unknown
		void SetParameter(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value);
		void SetParameter2(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value);
		void SetParameter3(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value);
		void SetParameter4(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value);
		void SetParameter5(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value);

		math::Matrix unknown10;
		math::Matrix unknown50;
		math::Matrix unknown90;
		void* data;
		ParticleAttributes attributes;
		unsigned char unknown240[0xC];
		float unknown24C;
		float unknown250;
		float unknown254;
		float unknown258;
		float unknown25C;
		float unknown260;
		float unknown264;
		float unknown268;
		float unknown26C;
		float unknown270;
		float unknown274;
		// The most particles the generator keeps alive
		int particleCount;
		// Set from the state that holds the generator (0x1070AF70)
		int unknown27C;
		float unknown280;
		unsigned char unknown284[0xD];
		bool unknown291;
		bool unknown292;
		unsigned char unknown293[1];
		float unknown294;
		unsigned char unknown298[8];
		math::Matrix transform;
		unsigned char unknown2E0[0x10];
		// The indices of the particles that are free
		ParticleIndexList indices;
	};

	// The kinds of generator (RTTI names; only the types are used so far)
	class ParticlePointGenerator : public ParticleGenerator
	{
	public:
		// The channels the generator's shape is animated with (RTTI name pure3d::ParticlePointGenerator::GeneratorAnimationState)
		class GeneratorAnimationState : public RefCounted
		{
		public:
			// 0x10741E40: takes a copy of the group's channels
			explicit GeneratorAnimationState(AnimationGroup* group);
			// 0x10740740
			virtual ~GeneratorAnimationState();

			Float1Channel* hosp;
			Float1Channel* vesp;
			Float1Channel* rdva;
		};

		// 0x10746B40 / 0x10746BB0 / 0x10746C40 / 0x10746CD0
		ParticlePointGenerator(unsigned int dataArgument, int maxParticles);
		ParticlePointGenerator(const ParticlePointGenerator& other);
		ParticlePointGenerator(const ParticlePointGenerator& other, int maxParticles);
		virtual ~ParticlePointGenerator();

		// Slot 3 (0x107407A0), 4 (0x10746D20), 5 (0x10746CF0)
		virtual bool Unknown3();
		virtual ParticleGenerator* Unknown4(int maxParticles);
		virtual ParticleGenerator* Unknown5();
		virtual void Unknown7();
		virtual void Update(ParticleUpdateData* data);
		virtual void Generate(ParticleUpdateData* data, void* unknownE4);
		// Slot 6 (0x10741F10)
		virtual void Unknown6(float time);
		// 0x10740180, 0x107401A0, 0x107401C0
		void SetUnknown420(float value);
		void SetUnknown424(float value);
		void SetUnknown428(float value);

		GeneratorAnimationState* animation;
		float hosp;
		float vesp;
		float rdva;
		float unknown420;
		float unknown424;
		float unknown428;
		float unknown42C;
	};

	class ParticlePlaneGenerator : public ParticleGenerator
	{
	public:
		// The channels the generator's shape is animated with (RTTI name pure3d::ParticlePlaneGenerator::GeneratorAnimationState)
		class GeneratorAnimationState : public RefCounted
		{
		public:
			// 0x10741F90
			GeneratorAnimationState();
			// 0x10741FE0: takes a copy of the group's channels
			explicit GeneratorAnimationState(AnimationGroup* group);
			// 0x107407B0
			virtual ~GeneratorAnimationState();

			Float1Channel* wdt;
			Float1Channel* hgt;
			Float1Channel* hosp;
			Float1Channel* vesp;
			Float1Channel* rdva;
		};

		// 0x10746D50 / 0x10746E10 / 0x10746ED0 / 0x10746FA0
		ParticlePlaneGenerator(unsigned int dataArgument, int maxParticles);
		ParticlePlaneGenerator(const ParticlePlaneGenerator& other);
		ParticlePlaneGenerator(const ParticlePlaneGenerator& other, int maxParticles);
		virtual ~ParticlePlaneGenerator();

		// Slot 3 (0x10740820), 4 (0x10746FF0), 5 (0x10746FC0)
		virtual bool Unknown3();
		virtual ParticleGenerator* Unknown4(int maxParticles);
		virtual ParticleGenerator* Unknown5();
		virtual void Unknown7();
		virtual void Update(ParticleUpdateData* data);
		virtual void Generate(ParticleUpdateData* data, void* unknownE4);
		// Slot 6 (0x10742120)
		virtual void Unknown6(float time);
		// 0x107401E0 - 0x107402A0
		void SetUnknown428(float value);
		void SetUnknown42C(float value);
		void SetUnknown430(float value);
		void SetUnknown434(float value);
		void SetUnknown438(float value);
		void SetUnknown43C(float value);
		void SetUnknown440(float value);

		GeneratorAnimationState* animation;
		float wdt;
		float hgt;
		float hosp;
		float vesp;
		float rdva;
		float unknown428;
		float unknown42C;
		float unknown430;
		float unknown434;
		float unknown438;
		float unknown43C;
		float unknown440;
		unsigned char unknown444[0xC];
	};

	class ParticleSphereGenerator : public ParticleGenerator
	{
	public:
		// The channels the generator's shape is animated with (RTTI name pure3d::ParticleSphereGenerator::GeneratorAnimationState)
		class GeneratorAnimationState : public RefCounted
		{
		public:
			// 0x107421D0
			GeneratorAnimationState();
			// 0x10742210: takes a copy of the group's channels
			explicit GeneratorAnimationState(AnimationGroup* group);
			// 0x10740830
			virtual ~GeneratorAnimationState();

			Float1Channel* rad;
			Float1Channel* rdva;
		};

		// 0x10747020 / 0x10747080 / 0x107470F0 / 0x10747160
		ParticleSphereGenerator(unsigned int dataArgument, int maxParticles);
		ParticleSphereGenerator(const ParticleSphereGenerator& other);
		ParticleSphereGenerator(const ParticleSphereGenerator& other, int maxParticles);
		virtual ~ParticleSphereGenerator();

		// Slot 3 (0x10740870), 4 (0x107471B0), 5 (0x10747180)
		virtual bool Unknown3();
		virtual ParticleGenerator* Unknown4(int maxParticles);
		virtual ParticleGenerator* Unknown5();
		virtual void Unknown7();
		virtual void Update(ParticleUpdateData* data);
		virtual void Generate(ParticleUpdateData* data, void* unknownE4);
		// Slot 6 (0x107422B0)
		virtual void Unknown6(float time);
		// 0x107402C0, 0x107402E0
		void SetUnknown41C(float value);
		void SetUnknown420(float value);

		GeneratorAnimationState* animation;
		float rad;
		float rdva;
		float unknown41C;
		float unknown420;
		unsigned char unknown424[0xC];
	};

	class ParticleGridGenerator : public ParticleGenerator
	{
	public:
		// The channels the generator's shape is animated with (RTTI name pure3d::ParticleGridGenerator::GeneratorAnimationState)
		class GeneratorAnimationState : public RefCounted
		{
		public:
			// 0x10742310
			GeneratorAnimationState();
			// 0x10742360: takes a copy of the group's channels
			explicit GeneratorAnimationState(AnimationGroup* group);
			// 0x10740880
			virtual ~GeneratorAnimationState();

			Float1Channel* wdt;
			Float1Channel* hgt;
			Float1Channel* hosp;
			Float1Channel* vesp;
			Float1Channel* rdva;
			Float1Channel* hspc;
			Float1Channel* vspc;
		};

		// 0x107471E0 / 0x107472B0 / 0x10747390 / 0x10747470
		ParticleGridGenerator(unsigned int dataArgument, int maxParticles);
		ParticleGridGenerator(const ParticleGridGenerator& other);
		ParticleGridGenerator(const ParticleGridGenerator& other, int maxParticles);
		virtual ~ParticleGridGenerator();

		// Slot 3 (0x10740920), 4 (0x107474C0), 5 (0x10747490)
		virtual bool Unknown3();
		virtual ParticleGenerator* Unknown4(int maxParticles);
		virtual ParticleGenerator* Unknown5();
		virtual void Unknown7();
		virtual void Update(ParticleUpdateData* data);
		virtual void Generate(ParticleUpdateData* data, void* unknownE4);
		// Slot 6 (0x10742500)
		virtual void Unknown6(float time);
		// 0x10740300 - 0x10740380, 0x107403A0, 0x107403C0
		void SetUnknown438(float value);
		void SetUnknown43C(float value);
		void SetUnknown440(float value);
		void SetUnknown444(float value);
		void SetUnknown448(float value);
		void SetUnknown430(float value);
		void SetUnknown434(float value);

		GeneratorAnimationState* animation;
		float wdt;
		float hgt;
		float hosp;
		float vesp;
		float rdva;
		float hspc;
		float vspc;
		float unknown430;
		float unknown434;
		float unknown438;
		float unknown43C;
		float unknown440;
		float unknown444;
		float unknown448;
		unsigned char unknown44C[4];
	};

	class ParticleMeshGenerator : public ParticleGenerator
	{
	public:
		// The vertex data of the mesh the generator emits from (RTTI name pure3d::ParticleMeshGenerator::MeshData; 0x38
		// bytes, made on first use)
		class MeshData : public RefCounted
		{
		public:
			// 0x107476C0 (its body is expanded where the generator makes the data)
			MeshData()
			{
				unknown8 = 0;
				unknownC = 0;
				unknown14 = 0;
				unknown18 = 0;
				unknown20 = 0;
				unknown24 = 0;
			}
			// 0x107476F0 (the deleting destructor is 0x10747850)
			virtual ~MeshData();

			char* unknown8;
			void* unknownC;
			unsigned char unknown10[4];
			char* unknown14;
			void* unknown18;
			unsigned char unknown1C[4];
			char* unknown20;
			void* unknown24;
			unsigned char unknown28[0x10];
		};

		// 0x107477F0: the data, made on first use
		MeshData* GetMeshData();

		// 0x107474F0 / 0x10747550 / 0x107475C0 / 0x10747640
		ParticleMeshGenerator(unsigned int dataArgument, int maxParticles);
		ParticleMeshGenerator(const ParticleMeshGenerator& other);
		ParticleMeshGenerator(const ParticleMeshGenerator& other, int maxParticles);
		virtual ~ParticleMeshGenerator();

		// Slot 3 (0x10740930), 4 (0x10747690), 5 (0x10747660)
		virtual bool Unknown3();
		virtual ParticleGenerator* Unknown4(int maxParticles);
		virtual ParticleGenerator* Unknown5();
		virtual void Unknown7();
		// Slot 9 (Update) is the base's (0x107A0340)
		virtual void Generate(ParticleUpdateData* data, void* unknownE4);
		// Slot 6 (0x107425F0): only the base's animation
		virtual void Unknown6(float time);
		// 0x107403E0: the three components at +0x410
		void SetUnknown410(const math::Vector& value);
		// 0x10740940 / 0x10740950
		int GetUnknown424();
		void SetUnknown424(int value);

		float unknown410;
		float unknown414;
		float unknown418;
		MeshData* meshData;
		int unknown420;
		int unknown424;
		unsigned char unknown428[8];
	};

	class MeshState : public PrimitiveState
	{
	public:
		// 0x10707970 (0x3C bytes): a state of the mesh; the description makes the two vertex buffers it keeps, the
		// last argument is held at +0x2C
		MeshState(Mesh* mesh, const ShaderParameters* vertices, VertexOffsetList* expression);
		// 0x10707CA0: a copy of a state (its controllers are cloned, its vertex buffers made again)
		MeshState(const MeshState& other);
		// 0x10707A00
		virtual ~MeshState();
		// Slots 3 - 8: 0x10707E70 makes a copy, 0x107074F0 advances the controllers (and swaps the vertex buffers),
		// 0x107075A0 and 0x107075F0 pass their reset and question on, 0x10707650 gives the box of the mesh,
		// 0x10707690 sets the source the controllers bind to
		virtual PrimitiveState* Unknown3();
		virtual void Update(float dt);
		virtual void Unknown5();
		virtual bool Unknown6();
		virtual void GetBoundingBox(math::AABB* box);
		virtual void Unknown8(void* source);
		// 0x10707A60 / 0x10707AA0 / 0x10707AC0: take a reference to the controller at +0x1C / +0x24 / +0x28
		void SetController1(FrameController* value);
		void SetController2(FrameController* value);
		void SetController3(FrameController* value);
		// 0x10707660, 0x10707670, 0x10707680
		FrameController* GetController1();
		FrameController* GetController2();
		FrameController* GetController3();
		// 0x10707640: the offsets of the expression the controllers mix into the state
		VertexOffsetList* GetExpression();

		unsigned char unknown10[0xC];
		ShaderAnimationController* controller1;
		ShaderAnimationController* controller20;
		SimpleFrameController* controller2;
		VertexRegionAnimController* controller3;
		// The offsets of the expression (+0x2C), the two vertex buffers the state draws from (+0x30 / +0x34; the part
		// draws the one that is current) and which of them is current
		VertexOffsetList* expression;
		dxVertexBuffer* buffers[2];
		int unknown38;
	};

	class Skin;
	class SkinState;

	// RTTI: pure3d::MatrixPaletteList (base RefCounted, 3 slots, vftable 0x10EAF654; 0x14 bytes): the bone of every
	// palette entry of a skin (the prim group loader's unit has its constructor 0x10B8DFA0 and destructor 0x10B8DFC0)
	class MatrixPaletteList : public RefCounted
	{
	public:
		// The indices (a new[] block; 0x10610020 makes room for count of them, set to 0)
		struct Indices
		{
			void Resize(unsigned int count);
			// 0x1060FEE0: a new block of count copies of fill; false when there is one already
			bool Allocate(unsigned int count, const unsigned int& fill);

			unsigned int* begin;
			unsigned int* end;
			int unknown8;
		};

		MatrixPaletteList();

		Indices indices;
	};

	// 0x106E9820: the colour with its red and blue bytes swapped (name guess)
	unsigned int SwapColour(unsigned int colour);

	// 0x11209CB4: a flag the skin states are made with (name guess)
	extern bool gSkinStateFlag;

	// One entry of the queue a skin state is put on while its skinning job runs (0x10720CF0 pushes it, 0x1071F780
	// drains it); its first word is the list link, the second the state whose job is submitted
	struct SkinJobEntry
	{
		void* next;
		SkinState* state;
	};

	// One stream of vertices a skin state's job writes (0x18 bytes): whether the stream is there, where it starts in
	// the locked block, the pointers the job walks it with and the stride of its vertices (names are guesses)
	struct SkinStream
	{
		bool enabled;
		unsigned char unknown1[3];
		int offset;
		int start;
		int current;
		int end;
		int stride;
	};

	// What a skin state hands its job when the job runs on a worker thread (the record at +0x330 of the state; names
	// are guesses)
	struct SkinJobData
	{
		void* source;
		int destination;
		int unknown8;
		int count;
		int unknown10;
		const float* positionOffsets;
		const float* normalOffsets;
		const float* tangentOffsets;
		bool hasNormals;
		bool hasTangents;
		unsigned char unknown22[6];
		bool wide;
	};

	// One vertex of a skinned mesh as the skinning paths read it: four rows of four floats (the position, the normal,
	// the tangent and a fourth the paths do not use) and the four bones that move it. 0x50 bytes, and the assert of
	// the paths checks that the block they come in is 16-byte aligned.
	struct SkinVertex
	{
		math::Vector4 position;
		math::Vector4 normal;
		math::Vector4 tangent;
		math::Vector4 weights;
		unsigned short bones[4];
		unsigned char unknown48[8];
	};

	// The wider vertex record 0x1071B490 blends: one more row of four floats before the bone indices, so they sit
	// at +0x50 (0x60 bytes)
	struct SkinVertex2
	{
		math::Vector4 position;
		math::Vector4 normal;
		math::Vector4 tangent;
		math::Vector4 weights;
		math::Vector4 offset;
		unsigned short bones[4];
		unsigned char unknown58[8];
	};

	// The two poses a skin state blends over: the one at +0x7C is built by the state's Init, the one at +0x194 only
	// when it animates two of them (the flag at +0x2AC). mPoses holds the two of them.
	class SkinState : public PrimitiveState
	{
	public:
		// 0x10720810 (0x350 bytes): a state of the skin over the streams of the first two descriptions, the streams
		// it keeps itself (none for a skin the group does not animate) and the group's offset list; the flag is the
		// global 0x11209CB4 (argument names guessed)
		SkinState(Skin* skin, const ShaderParameters* stateStreams, const ShaderParameters* parameters,
			const ShaderParameters* stateParameters, VertexOffsetList* offsets, bool flag);
		// 0x10720A00: the copy a state's Unknown3 makes (its own buffers, not the other's)
		SkinState(const SkinState& other);
		// The callback the state's skinning task reports its result to (skin.cpp)
		class AsyncTaskAdaptor : public core::AsyncTaskCallback
		{
		public:
			// 0x1071B090
			AsyncTaskAdaptor();
			// 0x1071FCC0: hands the result on to the state at +4
			virtual void OnResult(int result);

			SkinState* mState;
		};

		// Slot 2 (the body is 0x1071FE10, the deleting destructor 0x107209E0)
		virtual ~SkinState();
		// Slots 3 - 9 and the state's own slot 10 (skin.cpp)
		virtual PrimitiveState* Unknown3();
		virtual void Unknown5();
		virtual bool Unknown6();
		virtual void GetBoundingBox(math::AABB* box);
		virtual void Unknown8(void* source);
		virtual void Unknown9();
		virtual Pose* GetPose();

		// 0x1071B070: the flag at +0x298
		bool GetUnknown298();
		// 0x1071B1B0: the pointer at +0x70 (the pose the state renders from)
		void* GetUnknown70();
		// 0x1071B200, 0x1071B210: the expression and its state at +0x74 / +0x78
		VertexOffsetList* GetExpression();
		VertexAnimKeyFrameList* GetExpressionState();
		// 0x1071B220, 0x1071B230
		FrameController* GetController1();
		FrameController* GetController2();
		// 0x1071B1D0: the pose the state blends towards (the second of mPoses)
		Pose* GetBlendPose();
		// 0x1071B1E0
		Pose* GetPose(int index);
		// 0x1071B170
		void SetBoundingBox(const math::AABB& box);
		// 0x1071B9A0: skins the vertices with the pose's skinning matrices, one bone each (the position through
		// the 4x4, the normal and the tangent through the 3x3), and writes the box of the positions
		void Unknown1071B9A0(math::Vector4* out, const SkinVertex* vertices, int count);
		// 0x1071B610: the same with the four bones of each vertex blended by its weights (the first step checks the
		// device and does nothing when it answers)
		void Unknown1071B610(math::Vector4* out, const SkinVertex* vertices, int count);
		// 0x1071BBD0 / 0x1071BEE0: the same without the tangent (four bones / one bone each)
		void Unknown1071BBD0(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071BEE0(math::Vector4* out, const SkinVertex* vertices, int count);
		// 0x1071C0C0 / 0x1071C390: the positions only
		void Unknown1071C0C0(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071C390(math::Vector4* out, const SkinVertex* vertices, int count);
		// 0x1071C530 - 0x1071D770: the same with the expression's offsets added to the vertices first (the
		// positions, normals and tangents, then the positions and normals, then the positions only; four bones or
		// one each) and 0x1071D960 - 0x1071E8F0 for the wider vertex record, which carries a second position
		// offset: the outputs are the skinned positions, normals and tangents and then the skinned offset
		void Unknown1071C530(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071CA40(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071CDC0(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071D1B0(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071D440(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071D770(math::Vector4* out, const SkinVertex* vertices, int count);
		void Unknown1071D960(math::Vector4* out, const SkinVertex2* vertices, int count);
		void Unknown1071DD60(math::Vector4* out, const SkinVertex2* vertices, int count);
		void Unknown1071DFF0(math::Vector4* out, const SkinVertex2* vertices, int count);
		void Unknown1071E390(math::Vector4* out, const SkinVertex2* vertices, int count);
		void Unknown1071E5D0(math::Vector4* out, const SkinVertex2* vertices, int count);
		void Unknown1071E8F0(math::Vector4* out, const SkinVertex2* vertices, int count);

		// 0x107211D0: the flag at +0x2AC (the state blends two poses while it is set)
		bool GetUnknown2AC();
		// 0x10721160: the frame's update (the controllers advance when the device's frame changed) and the skinning
		// job of this frame
		virtual void Update(float dt);
		// 0x10720CF0: the skinning job itself: locks the buffer, works out where each stream goes and either queues the
		// job for the worker or skins on the spot
		void Unknown10720CF0();
		// 0x1071EAE0: submits the skinning task
		void SubmitTask();
		// 0x1071F8A0: the skinning task is done: gives the pose back, unlocks the buffer and signals the event at +0x14
		void FinishTask(int result);
		// 0x1071F840: takes a reference to the key frame list at +0x78 (the expression the skin's vertices follow)
		void SetExpressionState(VertexAnimKeyFrameList* list);
		// 0x1071F860 / 0x1071F880: take a reference to the state's controller at +0x2DC / +0x2E0
		void SetController1(FrameController* value);
		void SetController2(FrameController* value);

		int unknown10;
		unsigned char unknown14[0xC];
		// 0x20: the skinning task of this state (0x1071EAE0 submits it, 0x1071EAF0 is its body; the task's callback
		// carries the state at +4)
		core::AsyncTaskJob job;
		unsigned char unknown68[8];
		// 0x70: the pose the state renders from (its skinning matrices at +0x38 are the bone matrices the
		// skinning paths read). GetUnknown70 hands it out as a void pointer, as the engine's callers use it.
		Pose* pose;
		VertexOffsetList* expression;
		VertexAnimKeyFrameList* expressionState;
		unsigned char unknown7C[0x21C];
		bool unknown298;
		unsigned char unknown299[0x13];
		bool unknown2AC;
		unsigned char unknown2AD;
		// 0x2AE: set while nothing is to be skinned
		bool unknown2AE;
		unsigned char unknown2AF;
		// The vertex buffers the skinned vertices go into (the engine's callers take them for poses and groups; the
		// job locks the one mPoseIndex names, as a PrimBuffer)
		Pose* mPoses[2];
		int mBlendIndex;
		int mFrame;
		int mPoseIndex;
		math::AABB bounds;
		ShaderAnimationController* controller1;
		FrameController* controller2;
		// The positions, normals and tangents the job writes
		SkinStream streams[3];
		// 0x32C: set while a job holds the locked buffer
		bool jobPending;
		unsigned char unknown32D[3];
		SkinJobData* jobData;
		unsigned char unknown334[8];
		SkinJobEntry entry;
		unsigned char unknown344[0xC];
	};

	// The instanced skin: a primitive whose parts are drawn from a skin state's pose (skin.cpp). The layout is
	// partial: its shader parameters are at +0x20 (0x107202B0 copies them out), the bounding box at +0x26C, the
	// centre at +0x284 and the vertex buffer at +0x144 (+0x148 its stream).
	class Skin : public Primitive
	{
	public:
		// Slots 3 - 7 and 9 - 12 (skin.cpp)
		virtual void Draw(const core::Name<core::CaseInsensitiveKey32>* shader, PrimitiveState* state,
			const math::Matrix* world, const PrimStreamParameters* parameters, PartBinding* binding);
		virtual void Unknown4(Shader* shader);
		virtual void GetBoundingBox(math::AABB* box);
		virtual void GetCentre(math::Vector* centre);
		virtual bool FillBatch(void* batch, PrimitiveState* state, bool* unknown);
		virtual int GetUnknown9();
		virtual void SetUnknown10(int value);
		virtual void SetBoundingBox(const math::AABB& box);
		virtual void SetCentre(const math::Vector4& centre);

		// 0x1071EFB0: the word at +0x1C (the kind of primitive the batch carries)
		unsigned int GetUnknown1C();
		// 0x10720220: takes the primitive's flags from the shader's (called by Unknown4; name guess)
		void SetFlagsFromShader();
		// 0x1071ED40: the description of the index buffer at +0x148 (name guess)
		void GetIndexDescription(IndexBufferDescription* description);
		// 0x1071FF00 (0x29C bytes): a skin of the streams of the first description (the second and the third are
		// the mesh's and the state's when the group animates some; argument names guessed)
		Skin(const ShaderParameters* parameters, const ShaderParameters* meshParameters,
			const ShaderParameters* stateParameters, const IndexBufferDescription* indices, int unknown);
		// 0x1071F940
		virtual ~Skin();
		// 0x1071EFE0: unlocks the vertex buffer when there is one
		void UnlockBuffer();
		// 0x1071EFC0: does nothing (name unknown)
		void Unknown1071EFC0();
		// 0x1071EFD0 / 0x1071EFF0: lock and unlock the indices (the object at +0x148)
		void LockIndices(dxIndexBufferState* lock);
		void UnlockIndices();
		// 0x1071FAF0: describes the skin's own vertex data (+0x138) as a lock; 0x1071FA00: locks the vertex buffer
		// (an empty lock without one); 0x1071FA50: describes the block at +0x264 (names guessed)
		void DescribeSource(dxVertexDeclaration* lock);
		void LockBuffer(dxVertexDeclaration* lock);
		void DescribeUnknown264(dxVertexDeclaration* lock);
		// 0x107202C0: builds the skin's vertex data out of what the loader read and the bone palette
		void Finish(MatrixPaletteList* palettes);
		// 0x1071F000: fills the parameters with the descriptor of the buffer
		void FillBufferDesc(ShaderParameters* parameters);
		// 0x107202B0: copies the skin's own shader parameters
		void GetParameters(ShaderParameters* parameters);
		// 0x1071F020: the vertex data the engine draws from and its size (0x50 when the data comes from +0x140)
		void GetDrawData(void** data, int* size);

		unsigned int unknown1C;
		// 0x20: the shader parameters of the skin (GetParameters hands out a copy)
		ShaderParameters parameters;
		// 0x138: the vertex data of the last skinning job; 0x13C its size and 0x140 the fallback block
		void* unknown138;
		int unknown13C;
		void* unknown140;
		// 0x144: the vertex buffer the skinned vertices go into
		PrimBuffer* buffer;
		// 0x148: the group list of this skin's geometry (the batch is prepared through it): the index buffer
		union
		{
			PrimGroupList* stream;
			dxIndexBuffer* indexBuffer;
		};
		// 0x14C: the streams the skin's states keep (0x1071FA50 describes them, with the block at +0x264)
		ShaderParameters stateParameters;
		void* unknown264;
		int unknown268;
		math::AABB bounds;
		math::Vector4 centre;
		int unknown294;
		// 0x298: set when each vertex has one bone, clear when it has four
		bool unknown298;
	};

	struct VertexBufferDescription;
	struct IndexBufferDescription;
	class dxVertexBuffer;
	class dxIndexBuffer;

	class GpuSkin;

	class GpuSkinState : public PrimitiveState
	{
	public:
		// 0x10B87040, 0x10B87050
		FrameController* GetController();
		void Unknown10B87050(float value);
		// 0x1072DEC0: the object at +0x1C (a buffer; the draw reads its word at +0x38)
		int* GetBuffer();
		// 0x1072DDA0 (0x40 bytes): a state of the gpu skin; 0x1072E100: a copy of a state; 0x1072E190: the destructor
		GpuSkinState(GpuSkin* skin);
		GpuSkinState(const GpuSkinState& other);
		virtual ~GpuSkinState();
		// Slots 3 - 8: 0x1072E1C0 makes a copy, 0x1072DDE0 advances the shader animation once per frame of the
		// device, 0x1072DE20 and 0x1072DE40 pass its reset and its question on, 0x1072DE60 gives the box at +0x24,
		// 0x1072DEE0 sets the source the animation binds to
		virtual PrimitiveState* Unknown3();
		virtual void Update(float dt);
		virtual void Unknown5();
		virtual bool Unknown6();
		virtual void GetBoundingBox(math::AABB* box);
		virtual void Unknown8(void* source);
		// 0x1072DE90: the box at +0x24; 0x1072E1E0: takes a reference to the shader animation at +0x3C (the prim
		// group loader hands it the one of the group; names guessed); 0x1072DED0: hands it out
		void SetBoundingBox(const math::AABB& box);
		void SetShaderController(ShaderAnimationController* controller);
		ShaderAnimationController* GetShaderController();

		unsigned char unknown10[0xC];
		core::IRefCount* buffer;
		// The frame of the device the animation was last advanced in
		int unknown20;
		math::AABB bounds;
		ShaderAnimationController* shaderController;
	};

	// The instanced skin the device skins: a primitive whose parts are drawn from a skin state's pose by a vertex
	// shader (gpuskin.cpp). The members the draw reads are named here; the layout is partial.
	class GpuSkin : public Primitive
	{
	public:
		// 0x1072E3E0: the buffers are made from the descriptions (the second may be empty) and held
		GpuSkin(const VertexBufferDescription* vertices, const IndexBufferDescription* indices, unsigned int kind);
		// 0x1072E200
		virtual ~GpuSkin();
		virtual void Draw(const core::Name<core::CaseInsensitiveKey32>* shader, PrimitiveState* state,
			const math::Matrix* world, const PrimStreamParameters* parameters, PartBinding* binding);
		// 0x1072E4F0: the shader goes to the base and to the skin's own state (not reconstructed)
		virtual void Unknown4(Shader* shader);
		virtual void GetBoundingBox(math::AABB* box);
		virtual void GetCentre(math::Vector* centre);
		virtual bool FillBatch(void* batch, PrimitiveState* state, bool* unknown);
		virtual int GetUnknown9();
		virtual void SetUnknown10(int value);
		virtual void SetBoundingBox(const math::AABB& box);
		virtual void SetCentre(const math::Vector4& centre);

		// 0x1072E380 / 0x1072E070: lock the vertex buffer (an empty lock without one) and the indices; 0x1072E080 /
		// 0x1072E090 let go of them; 0x1072E290 takes a reference to the bone palette at +0x140 (names guessed)
		void LockBuffer(dxVertexDeclaration* lock);
		void LockIndices(dxIndexBufferState* lock);
		void UnlockBuffer();
		void UnlockIndices();
		void SetPalette(MatrixPaletteList* palettes);
		// 0x1072E060 / 0x1072E0A0: the kind of primitive at +0x1C and the bone palette (names guessed)
		unsigned int GetKind();
		MatrixPaletteList* GetPalette();
		// 0x1072DF00: the description of the index buffer (name guess)
		void GetIndexDescription(IndexBufferDescription* description);
		// 0x1072E3D0: the shader parameters the device is set up with
		void GetParameters(ShaderParameters* out);

		// The kind of primitive the batch carries
		unsigned int unknown1C;
		// The shader parameters the device is set up with
		ShaderParameters parameters;
		// 0x138: the vertex buffer the skin is drawn from, 0x13C its index buffer and 0x140 the bone palette (the draw
		// descriptor takes the address 8 bytes into it)
		dxVertexBuffer* unknown138;
		dxIndexBuffer* unknown13C;
		MatrixPaletteList* unknown140;
		math::AABB bounds;
		math::Vector4 centre;
		int unknown16C;

	private:
		// 0x1072E2F0: takes the primitive's flags from the shader's (called by Unknown4; name guess)
		void SetFlagsFromShader();
	};

	// RTTI: pure3d::PSAsyncTaskCallback (base core::AsyncTaskCallback, one slot): the callback of the update task of a
	// particle system state; it signals the counted event the state waits for
	class PSAsyncTaskCallback : public core::AsyncTaskCallback
	{
	public:
		// 0x10709AB0
		PSAsyncTaskCallback();
		// 0x1073FD00: signals the event
		virtual void OnResult(int result);

		// A counted event (core::EventReset)
		int event[2];
		unsigned char unknownC[4];
	};

	class ParticleController;

	// The per-instance state of a particle system. The setters and parameter forwarders are inline (0x107E8060 -
	// 0x107E80D0 and 0x107E8AA0 - 0x107E8B30 are out-of-line copies); the rest is in the particle module.
	class ParticleSystemState : public PrimitiveState
	{
	public:
		// What the states made from one system share (RTTI pure3d::ParticleSystemState::SharedDetails): the block
		// of data of the system and the tables that say where its attributes are
		struct SharedDetails : public RefCounted
		{
			unsigned char unknown8[0x1CC];
			unsigned char* block;
			unsigned char unknown1D8[8];
			ParticleAttributeTable* attributes1E0;
			unsigned char unknown1E4[0xC];
			ParticleAttributeTable* attributes1F0;
			unsigned char unknown1F4[4];
			ParticleAttributeTable* attributes1F8;
		};

		// 0x1073FD30: prepares the update of the particles and submits its task (called through 0x10709C00)
		void BeginUpdate(float x, float y, float z, bool flag);
		// 0x1079F570: the body of the update task (the system's channels, the generator, the kernels)
		void UpdateParticles(ParticleUpdateData* data);
		// 0x1079F320: the box around the particles, in the emitter's space
		void UpdateBounds(ParticleUpdateData* data);
		// 0x1070C560: counts the live particles (into liveCount); returns how many of the block to update
		unsigned int CountParticles();
		// 0x106E9940: the flag at +0x3F4, or the parent's when it is inherited
		bool GetUnknown3F4();
		// 0x10709D60: the emitter transform
		math::Matrix* GetTransform();
		// 0x10709D70: the first member of the generator of the state that owns the data
		void* GetGeneratorUnknown10();
		// 0x10709E70, 0x10709E50, 0x10709E40, 0x10709CC0, 0x10709CD0
		void Unknown10709E70(float value);
		void Unknown10709E50(float value);
		void Unknown10709E40(bool value);
		void Unknown10709CC0(bool value);
		void Unknown10709CD0();
		// 0x10709CE0: the flag at +0x490
		bool GetUnknown490();
		// 0x106ED9D0: the flag at +0x4BC, or the parent's when it is inherited
		bool GetUnknown4BC();
		// 0x106E9910 / 0x106E9920 / 0x106E98D0 / 0x106E9970: the members at +0x4B8, +0x4BD, +0x49C and +0x3BC
		bool GetUnknown4B8();
		bool GetInheritUnknown4BC();
		float GetUnknown49C();
		ParticleGenerator* GetGenerator();
		// 0x10709D30: the emitter transform (handed on to the generator)
		void SetTransform(const math::Matrix& transform);
		// Slots 4 and 6: 0x10709C40 advances the controllers while the time step is not zero, 0x10709CF0 answers whether
		// the update controller has finished and the generator has nothing left (names guessed)
		virtual void Update(float dt);
		virtual bool Unknown6();
		// Slots 5 and 7: 0x1070D220 resets the generator and the controller, 0x1070D9A0 gives the box around the particles
		// (the parent's when it is inherited)
		virtual void Unknown5();
		virtual void GetBoundingBox(math::AABB* box);
		// 0x1070C340 (not reconstructed)
		void Unknown1070C340();
		// 0x1070BD00 - 0x1070BE20: the arrays of an entry of the lists of the attributes (vectors, four-component
		// vectors, floats, floats) of the state that owns them (the parent's when inherited)
		particles::Span GetSpan0(int index);
		particles::Span GetSpan1(int index);
		particles::Span GetSpan2(int index);
		particles::Span GetSpan3(int index);
		// 0x106E9980: the number of particles of the state that owns them (the parent's when inherited)
		unsigned int GetParticleCount();
		// 0x10709C00: starts the update unless the state takes its values from its parent
		void StartUpdate(float x, float y, float z, bool flag);
		// 0x10709D90: hands the value on to the generator
		void SetGeneratorUnknown254(float value);
		// 0x10709E90 / 0x10709EA0 / 0x10709EB0 / 0x10709F10: the values at +0x494, +0x498, +0x491 and +0x4BA
		float GetUnknown494();
		float GetUnknown498();
		bool GetUnknown491();
		void SetUnknown4BA(bool value);
		// 0x10709EE0: the frame rate of the update controller times the value
		float ScaleByFrameRate(float value);
		// 0x1070AEB0 - 0x1070AF40: element n of the arrays of values at +0x2E0 (floats), +0x2F8 (pairs), +0x308
		// (vectors) and +0x32C (matrices) of the state that owns them (the parent's when inherited)
		float GetValue(int index);
		float* GetPair(int index);
		math::Vector* GetVector(int index);
		math::Matrix* GetMatrix(int index);
		// 0x1070AB60: makes the state follow another one (the four words at +0x4C4 come from the values) and makes the
		// vertex buffers its draw needs
		void SetParent(ParticleSystemState* newParent, const int* values);
		// 0x1070AF70: holds the generator and tells it the value at +0x4B4
		void SetGenerator(ParticleGenerator* newGenerator);

		void SetUnknown49C(float value)
		{
			unknown49C = value;
		}
		void SetUnknown4A4(float value)
		{
			unknown4A4 = value;
		}
		void SetUnknown4A8(float value)
		{
			unknown4A8 = value;
		}
		void SetUnknown4B8(bool value)
		{
			unknown4B8 = value;
		}
		void SetGeneratorParameter(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value)
		{
			if (generator)
			{
				generator->SetParameter(key, type, value);
			}
		}
		// Two override parameters are the state's own, the rest go to the generator
		void SetOverride(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value)
		{
			if (key == gParticleKey1127F2AC)
			{
				override414 = *(const float*)value;
			}
			else if (key == gParticleKey1127F330)
			{
				override418 = *(const float*)value;
			}
			else if (generator)
			{
				generator->SetParameter4(key, type, value);
			}
		}
		// Two bias parameters and the four channels of a bias colour are the state's own (the colour's index is
		// looked up once), the rest go to the generator
		void SetBias(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value)
		{
			static unsigned int sColourIndex = GetParticleManager()->FindParameter(gParticleKey1127F254);
			if (key == gParticleKey1127F2AC)
			{
				bias40C = *(const float*)value;
			}
			else if (key == gParticleKey1127F330)
			{
				bias410 = *(const float*)value;
			}
			else if (key == gParticleKey1127F164)
			{
				biasColours[sColourIndex].r = (unsigned int)(*(const float*)value * 255.0f);
			}
			else if (key == gParticleKey1127F314)
			{
				biasColours[sColourIndex].g = (unsigned int)(*(const float*)value * 255.0f);
			}
			else if (key == gParticleKey1127F138)
			{
				biasColours[sColourIndex].b = (unsigned int)(*(const float*)value * 255.0f);
			}
			else if (key == gParticleKey1127F2B8)
			{
				biasColours[sColourIndex].a = (unsigned int)(*(const float*)value * 255.0f);
			}
			else if (generator)
			{
				generator->SetParameter5(key, type, value);
			}
		}
		void SetGeneratorParameter2(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value)
		{
			if (generator)
			{
				generator->SetParameter2(key, type, value);
			}
		}
		void SetGeneratorParameter3(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value)
		{
			if (generator)
			{
				generator->SetParameter3(key, type, value);
			}
		}

		unsigned char unknown10[0xC];
		// The update kernels that run in UpdateParticles (bit n: kernel n)
		unsigned int updateKernels;
		// What the update task reports to
		PSAsyncTaskCallback taskCallback;
		// The task that runs UpdateParticles (0x107A0310)
		core::AsyncTaskJob job;
		unsigned char unknown78[0xC];
		// 1 - 5: the generator is a point, plane, sphere, grid or mesh generator
		int generatorType;
		unsigned char unknown88[4];
		float unknown8C;
		float unknown90;
		float unknown94;
		bool unknown98;
		bool unknown99;
		unsigned char unknown9A[6];
		unsigned __int64 unknownA0;
		int unknownA8;
		unsigned int unknownAC;
		int unknownB0;
		int unknownB4;
		int unknownB8;
		math::Vector unknownBC;
		unsigned char unknownC8[4];
		int heap;
		unsigned char unknownD0[0x10];
		// Set by CountParticles
		unsigned int liveCount;
		unsigned char unknownE4[0x1D0];
		// The block of particle data: the tables give the offsets of the attributes in it
		unsigned char* block;
		unsigned char unknown2B8[8];
		ParticleAttributeTable* attributes2C0;
		unsigned char unknown2C4[4];
		ParticleAttributeTable* attributes2C8;
		unsigned char unknown2CC[4];
		ParticleAttributeTable* attributes2D0;
		unsigned char unknown2D4[4];
		ParticleAttributeTable* attributes2D8;
		unsigned char unknown2DC[4];
		float unknown2E0;
		float unknown2E4;
		float unknown2E8;
		float unknown2EC;
		float unknown2F0;
		float unknown2F4;
		unsigned char unknown2F8[0x10];
		math::Vector unknown308;
		math::Vector unknown314;
		math::Vector unknown320;
		math::Matrix unknown32C;
		math::Matrix unknown36C;
		// Indexed by the colour parameter (the members after the first colour are not colours)
		math::pddiColour biasColours[1];
		unsigned int particleCount;
		unsigned char unknown3B4[4];
		SharedDetails* shared;
		ParticleGenerator* generator;
		unsigned char unknown3C0[0x30];
		RefCountedBoolChannel* unknown3F0;
		bool unknown3F4;
		unsigned char unknown3F5[3];
		ShaderAnimationController* unknown3F8;
		ParticleController* unknown3FC;
		RefCountedFloat1Channel* unknown400;
		RefCountedFloat1Channel* unknown404;
		RefCountedVectorChannel* unknown408;
		float bias40C;
		float bias410;
		float override414;
		float override418;
		// The box around the particles (UpdateBounds) and the emitter transform
		math::AABB bounds;
		math::Matrix transform;
		// A reference the state holds (released by the destructor, copied by the copy constructor)
		void* unknown474;
		unsigned char unknown478[4];
		unsigned int unknown47C;
		// The two vertex buffers a state that takes its particles from a parent draws into (0x1070AB60)
		dxVertexBuffer* vertexBuffers[2];
		unsigned char unknown488[8];
		bool unknown490;
		bool unknown491;
		unsigned char unknown492[2];
		float unknown494;
		float unknown498;
		float unknown49C;
		float unknown4A0;
		float unknown4A4;
		float unknown4A8;
		unsigned char unknown4AC[8];
		int unknown4B4;
		bool unknown4B8;
		bool unknown4B9;
		// Set by 0x10709F10
		bool unknown4BA;
		bool unknown4BB;
		bool unknown4BC;
		bool inheritUnknown4BC;
		unsigned char unknown4BE[2];
		// The state this one was made from
		ParticleSystemState* parent;
		int unknown4C4;
		int unknown4C8;
		int unknown4CC;
		int unknown4D0;

	public:
		unsigned char Unknown106E9930();
		void Unknown10709C30(int a0);
		int Unknown10709DB0(int a0);
		int Unknown10709DC0(int a0);
		int Unknown10709DD0(int a0);
		int Unknown10709DE0(int a0);
	};
}

#endif
