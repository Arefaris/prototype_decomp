// engine::OLSProfileStorage (RTTI name, a engine::OLS::Callback): the profile storage of the online services. No assert
// path, the file name is a guess; only the dispatch of the events is reconstructed. The method names are guesses.
#include "code/engine/online/ols.h"

namespace engine
{
	class OLSProfileStorage : public OLS::Callback
	{
	public:
		virtual void OnMessage(OLSMessage* message);
		// 0x1088B1C0 / 0x1088B2E0 (not reconstructed): the handlers of the events of type 0 and 11
		void Unknown1088B1C0(OLSMessage* message);
		void Unknown1088B2E0(OLSMessage* message);
	};

	// FUNCTION: ENGINE 0x1088B4C0
	void OLSProfileStorage::OnMessage(OLSMessage* message)
	{
		if (message->type == 0)
		{
			Unknown1088B1C0(message);
		}
		if (message->type == 0xB)
		{
			Unknown1088B2E0(message);
		}
	}
}
