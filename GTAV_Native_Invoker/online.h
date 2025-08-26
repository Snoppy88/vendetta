bool FragmentCrash;
Object Lampes = 0;

void nullFunc(int i) {};
namespace runlater {
	void (*saveFunc)(int);
	bool runlaterBool = false;
	int runlaterInterval = 0;
	int callVar = 0;
	int current = 0;
	void loop() {
		if (runlaterBool == true) {
			current++;
			if (current > runlaterInterval) {
				current = 0;
				runlaterBool = false;
				saveFunc(callVar);
			}
		}
	}
	void runlater(int interval, void(*f)(int) = nullFunc, int callVarr = 0) {
		current = 0;
		runlaterBool = true;
		saveFunc = f;
		callVar = callVarr;
		runlaterInterval = interval;
	}
}

void print2(char* text, int time = 2000) {
	UI::_0xF42C43C7("STRING"/*"CnCTG_IN_BF"*/);
	UI::_ADD_TEXT_COMPONENT_STRING(text);
	UI::_0x38F82261(time/*3000*/, 1);
	printf("%s\n", text);
}

void BreakLamp(int nothing)
{
	if (Lampes && ENTITY::DOES_ENTITY_EXIST(Lampes))
	{
		OBJECT::BREAK_OBJECT_FRAGMENT_CHILD(Lampes, 1, false);
	}
}

void DeleteLamp(int nothing)
{
	if (Lampes && ENTITY::DOES_ENTITY_EXIST(Lampes))
	{
		ENTITY::SET_ENTITY_AS_MISSION_ENTITY(Lampes, true, true);
		ENTITY::DELETE_ENTITY(&Lampes);
		Lampes = 0;
	}
}

void CrashPlayerLamp(int player)
{
	FragmentCrash = true;
}