// The tags of a frame that the Scaleform GFx library inside the engine DLL runs (class names from the RTTI; method and
// member names are guesses).
#ifndef GFX_GFXEXECUTETAG_H
#define GFX_GFXEXECUTETAG_H

class GFxSprite;

// What a tag says it is: the character it places and the kind of the number
struct GFxResourceId
{
	GFxResourceId(unsigned int id, unsigned int type)
	{
		mId = id;
		mType = type;
	}

	unsigned int mId;
	unsigned int mType;
};

// The base of the tags (vftable 0x10E8E418, nine slots)
class GASExecuteTag
{
public:
	virtual ~GASExecuteTag()
	{
	}
	// slot 1
	virtual void Execute(GFxSprite* sprite);
	// slot 2
	virtual void ExecuteWithPriority(GFxSprite* sprite, int priority);
	// slot 3
	virtual void ExecuteState(GFxSprite* sprite);
	// slot 4
	virtual void ExecuteStateWithPriority(GFxSprite* sprite, int priority);
	// slots 5 - 7
	virtual bool IsRemoveTag() const;
	virtual bool IsActionTag() const;
	virtual bool IsInitImportActionsTag() const;
	// slot 8
	virtual GFxResourceId GetResourceId() const;
};

class GFxPlaceObject2 : public GASExecuteTag
{
public:
	virtual void Execute(GFxSprite* sprite);
	virtual void ExecuteState(GFxSprite* sprite);
};

class GFxRemoveObject2 : public GASExecuteTag
{
public:
	virtual void ExecuteState(GFxSprite* sprite);
	virtual bool IsRemoveTag() const;
};

class GFxSetBackgroundColor : public GASExecuteTag
{
public:
	virtual void ExecuteState(GFxSprite* sprite);
};

class GFxInitImportActions : public GASExecuteTag
{
public:
	virtual bool IsInitImportActionsTag() const;
};

class GASDoAction : public GASExecuteTag
{
public:
	virtual bool IsActionTag() const;
};

class GASDoInitAction : public GASDoAction
{
public:
	virtual bool IsActionTag() const;
};

#endif
