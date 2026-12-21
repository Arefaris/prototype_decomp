// The state bag of the Scaleform GFx library inside the engine DLL (RTTI: GFxSharedState): what is set on it goes to
// the bag it stands for. Method names are those of the library; members are guesses.
#ifndef GFX_GFXSHAREDSTATE_H
#define GFX_GFXSHAREDSTATE_H

class GFxState;

class GFxSharedState
{
public:
	virtual GFxSharedState* GetStateBagImpl() const;
	virtual ~GFxSharedState()
	{
	}
	virtual void SetState(int type, GFxState* state);
	virtual GFxState* GetStateAddRef(int type) const;
	virtual void GetStatesAddRef(GFxState** states, const int* types, unsigned int count) const;
};

#endif
