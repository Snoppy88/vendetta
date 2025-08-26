#include <cell/pad.h>
#include <cell/pad/pad_codes.h>
#include "util.h"
#include "Natives.h"
#include <self.h>
#include "functions.h"

bool FreezeSessionJACK;
bool FreezeSessionBoolean;

int BlackColorR = 0;
int BlackColorG = 0;
int BlackColorB = 0;

float fMenuTextOffset = 0.01300000000000000000000000000000f; // 0.01300000000000000000000000000000f
float fMenuTextSize = 0.35000000000000000000000000000000f; // 0.35000000000000000000000000000000f
float fMenuIncrement = 0.036f; // 0.03703703703703703703703703703704f
float fBannerPosX = 0.84895833333333333333333333333333f;	// 0.84895833333333333333333333333333f
float fBannerPosY = 0.08611111111111111111111111111111f;	// 0.08611111111111111111111111111111f
float fBannerSizeX = 0.22395833333333333333333333333333f;	// 0.22395833333333333333333333333333f
float fBannerSizeY = 0.09000000000000000000000000000000f;	// 0.09000000000000000000000000000000f
float fMenuScale = 1.0f;
int lastSelectedOption;

float textYCoord = 0.137f;

#pragma region Threading Stuff
int console_write(const char* s)
{
	uint32_t len;
	system_call_4(403, 0, (uint64_t)s, std::strlen(s), (uint64_t)&len);
	return_to_user_prog(int);
}
int HookFreezeThread;
void SubThread(uint64_t A)
{
loop:
	if (*(int*)0x223F0C0 == 0x01000000 && *(int*)0x223F0C4 == 0x01000000)
	{
		if ((HookFreezeThread = *(int*)0x1009D000, sleep(5000), HookFreezeThread == *(int*)0x1009D000))
		{
			console_write("Console crash detected, going back to xmb.\n");
			sys_process_exit(1);
		}
	}
	sleep(1000);
	goto loop;
}

sys_ppu_thread_t id;
sys_ppu_thread_t create_thread(void(*entry)(uint64_t), int priority, size_t stacksize, const char* threadname)
{
	if (sys_ppu_thread_create(&id, entry, 0, priority, stacksize, 0, threadname) != CELL_OK)
	{
		console_write("Failed to create thread, please restart your game.\n");
	}
	else
	{
		console_write("Started!\n");
	}
	return id;
}
#pragma endregion

void drawTextOptRight(char* text, int font, float x, float y, float scalex, float scaley, int r, int b, int g, int a, bool center)
{
	UI::SET_TEXT_FONT(font);
	UI::SET_TEXT_SCALE(scalex, scaley);
	if (optionCount == currentOption)
	{
		UI::SET_TEXT_COLOUR(BlackColorR, BlackColorG, BlackColorB, 255);
	}
	else
	{
		UI::SET_TEXT_COLOUR(r, g, b, a);
	}
	UI::SET_TEXT_RIGHT_JUSTIFY(true);
	UI::SET_TEXT_WRAP(0.0f, 0.96f);
	UI::SET_TEXT_CENTRE(center);
	UI::SET_TEXT_DROPSHADOW(0, 0, 0, 0, 0);
	//UI::SET_TEXT_OUTLINE();
	UI::_SET_TEXT_ENTRY("STRING");
	UI::_ADD_TEXT_COMPONENT_STRING(text);
	UI::_DRAW_TEXT(0.010f, y);
}

void RightText(char* option)
{
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		drawTextOptRight(option, 0, 0, (optionCount * 0.035f + textYCoord), 0.37f, 0.37f, 255, 255, 255, 255, false);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		drawTextOptRight(option, 0, 0, ((optionCount - (currentOption - maxOptions)) * 0.035f + textYCoord), 0.37f, 0.37f, 255, 255, 255, 255, false);
	}
}

void drawTextOpt(char* text, int font, float x, float y, float scalex, float scaley, int r, int b, int g, int a, bool center)
{
	UI::SET_TEXT_FONT(font);
	UI::SET_TEXT_SCALE(scalex, scaley);
	if (optionCount == currentOption)
	{
		UI::SET_TEXT_COLOUR(BlackColorR, BlackColorG, BlackColorB, 255);
	}
	else
	{
		UI::SET_TEXT_COLOUR(r, g, b, a);
	}
	UI::SET_TEXT_WRAP(0.0f, 1.0f);
	UI::SET_TEXT_CENTRE(center);
	UI::SET_TEXT_DROPSHADOW(0, 0, 0, 0, 0);
	//UI::SET_TEXT_OUTLINE();
	UI::_SET_TEXT_ENTRY("STRING");
	UI::_ADD_TEXT_COMPONENT_STRING(text);
	UI::_DRAW_TEXT(x, y);
}

//void addOption(char* option, char* info = NULL)
//{
//	optionCount++;
//	if (currentOption == optionCount)
//		infoText = info;
//	if (currentOption <= maxOptions && optionCount <= maxOptions)
//		drawText(option, optionsFont, textXCoord, (optionCount * 0.035f + 0.125f), 0.4f, 0.4f, optionsRed, optionsGreen, optionsBlue, optionsOpacity, false);
//	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
//		drawText(option, optionsFont, textXCoord, ((optionCount - (currentOption - maxOptions)) * 0.035f + 0.125f), 0.4f, 0.4f, optionsRed, optionsGreen, optionsBlue, optionsOpacity, false);
//}

void addBoolOption(char* option, bool* b00l, char* info = NULL)
{
	addOption(option, info);
	if (*b00l)
	{
		RightText("[X]");
	}
	else
	{
		RightText("[  ]");
	}
	if (currentOption == optionCount)
	{
		if (optionPress)
			*b00l = !*b00l;
	}
}

void addTitle(char* title)
{
	//normalMenuActions(); didnt work (desc was gone)
	drawText(title, bannerTextFont, fBannerPosX - (((fBannerSizeX * fMenuScale) * fMenuScale) / 2) + (0.004f * fMenuScale), fBannerPosY + ((((fBannerSizeY * fMenuScale) * fMenuScale) / 2) + ((fMenuIncrement * fMenuScale) / 2)) - (fMenuTextOffset * fMenuScale), (fMenuTextSize * fMenuScale), (fMenuTextSize * fMenuScale), 255, 255, 255, 255, 0);
}

void addSubmenuOption(char* option, int newSubmenu, char* info = NULL)
{
	addOption(option, info);
	if (currentOption == optionCount)
	{
		xInstruction = true;
		if (optionPress)
			changeSubmenu(newSubmenu);
	}
}

unsigned char ReadByte(int Address)
{
	return *(unsigned char*)Address;
}

bool NETWORK_IS_GAME_AND_PLAYER_READY()
{
	if (0 == (int)ReadByte(0x1D65D91) && NETWORK::NETWORK_IS_GAME_IN_PROGRESS() == true)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void resetVars()
{
	if (submenu != SUBMENU_DEFAULT)
		normalMenuActions();
	optionPress = false;
	rightPress = false;
	leftPress = false;
	fastRightPress = false;
	fastLeftPress = false;
	squarePress = false;
	infoText = NULL;
	instructionsSetupThisFrame = false;
	squareInstruction = false;
	xInstruction = false;
	lrInstruction = false;
}

bool NeverWanted = 1;
bool invincible = 1;
bool FakeLeaveProt = 1;

void FunctionLoop()
{
	if (keyboardActive)
	{
		if (GAMEPLAY::UPDATE_ONSCREEN_KEYBOARD() == 1)
		{
			keyboardActive = 0;
			switch (keyboardAction)
			{
			case 0: //addIntOption
				*keyboardVar = StoI(GAMEPLAY::GET_ONSCREEN_KEYBOARD_RESULT());
				break;
			}
		}
		else if (GAMEPLAY::UPDATE_ONSCREEN_KEYBOARD() == 2 || GAMEPLAY::UPDATE_ONSCREEN_KEYBOARD() == 3)
		{
			keyboardActive = 0;
		}
	}
	if (FragmentCrash)
	{
		int me = PLAYER::PLAYER_ID();

		if (selectedPlayer != me)
		{
			Hash hash = GAMEPLAY::GET_HASH_KEY("prop_fragtest_cnst_04");
			Vector3 Coords = ENTITY::GET_ENTITY_COORDS(PLAYER::GET_PLAYER_PED(selectedPlayer), false);
			Coords.z += 2.0f;
			print2("~y~Please wait....", 6000);
			STREAMING::REQUEST_MODEL(hash);

			if (STREAMING::HAS_MODEL_LOADED(hash))
			{
				Lampes = OBJECT::CREATE_OBJECT(hash, Coords.x, Coords.y, Coords.z, true, true, false);

				runlater::runlater(2000, BreakLamp);

				runlater::runlater(5000, DeleteLamp);
			}
		}
		FragmentCrash = false;
	}
	if (NeverWanted)
	{
		PLAYER::CLEAR_PLAYER_WANTED_LEVEL(PLAYER::PLAYER_ID());
		PLAYER::SET_MAX_WANTED_LEVEL(0);
	}
	else
	{
		PLAYER::SET_MAX_WANTED_LEVEL(6);
	}
	if (invincible)
	{
		PLAYER::SET_PLAYER_INVINCIBLE(playerPED, invincible);
	}
	if (FreezeSessionBoolean)
	{
		*(int*)0x0A8C328 = 0x4E800020;
	}
	else
	{
		*(int*)0x0A8C328 = 0x7C0802A6;
	}
	if (FreezeSessionJACK)
	{
		*(int*)0xA8B690 = 0x4E800020;
	}
	else
	{
		*(int*)0xA8B690 = 0x7C0802A6;
	}
	if (FakeLeaveProt)
	{
		if (NETWORK::NETWORK_IS_GAME_IN_PROGRESS() && NETWORK_IS_GAME_AND_PLAYER_READY() && !NETWORK::NETWORK_IS_IN_TRANSITION())
		{
			*(int*)0x9FBACC = 0x60000000;
		}
		else if (NETWORK::NETWORK_IS_GAME_IN_PROGRESS() && NETWORK_IS_GAME_AND_PLAYER_READY() == false)
		{
			*(int*)0x9FBACC = 0x2C030000;
		}
	}
	else
	{
		*(int*)0x9FBACC = 0x2C030000;
	}
}

int Hook()
{
	Write_Global(262250, 0x7FFFFFFF);//timeout
	Write_Global(262222, 0x7FFFFFFF);//timeout
	Write_Global(1325828, 0);//disable timeout (for being idle)
	monitorButtons(); 
	FunctionLoop();
	optionCount = 0;
	switch (submenu)
	{
		case SUBMENU_MAIN:
		{
			Title(">>> Vendetta <<<");
			Submenu(">>> Self", SUBMENU_SELF);
			Submenu(">>> Freezes", SUBMENU_FREEZES);
			Submenu(">>> Players", SUBMENU_PLAYERLIST);
			Submenu(">>> Settings", SUBMENU_SETTINGS);
		}break;
#pragma region Session Freezes
		case SUBMENU_FREEZES:
			Title("Session Freezes");
			addBoolOption("Serialize Boolean", &FreezeSessionBoolean, "");
			addBoolOption("Broadcast Data", &FreezeSessionJACK, "");
			switch (getOption())
			{
			//case 1: CrashPlayerLamp; break;
			}break;
#pragma endregion
#pragma region Self Options
		case SUBMENU_SELF:
		{
			Title("Self Options");
			addBoolOption("Godmode", &invincible);
			addBoolOption("Semi Godmode", &semiInvincible);
			addBoolOption("No Cops", &NeverWanted);
			addBoolOption("Breath Underwater", &breathUnderwater);
			addBoolOption("Wipe Blood", &wipeBlood);
			addOption("Max health");
			addOption("Max Armour");
			addOption("Suicide");
			addOption("Penetrate Armour");
			switch (getOption())
			{
			//case 1: invincible = invincible; break;
			case 2: SemiInvincible(); break;
			//case 2: NeverWanted(); break;
			case 4: BreathUnderwater(); break;
			case 5: WipeBlood(); break;
			case 6: MaxHealth(); break;
			case 7: MaxArmour(); break;
			case 8: Suicide(); break;
			case 9: PenetrateArmour(); break;
			}break;
		}break;
#pragma endregion
#pragma region Player list Options
	case SUBMENU_PLAYERLIST:
		Title("Players List");
		for (int i = 0; i < 18; i++)
		{
			addOption(PLAYER::GET_PLAYER_NAME(i));
		}
		if (optionPress && PLAYER::IS_PLAYER_PLAYING(currentOption - 1))
		{
			selectedPlayer = currentOption - 1;
			changeSubmenu(SUBMENU_PLAYERLISTOptions);
		}
		break;
#pragma endregion
#pragma region Player Options
	case SUBMENU_PLAYERLISTOptions:
		Title(PLAYER::GET_PLAYER_NAME(selectedPlayer));
		addSubmenuOption("Freeze Options", ClientFreezesSub);
		addBoolOption("Timeout", &ClientBlockSyncInt[selectedPlayer]);
		break;
#pragma endregion
#pragma region Client Crash
	case ClientFreezesSub:
		Title(PLAYER::GET_PLAYER_NAME(selectedPlayer));
		addTitle("Freeze Options");
		addOption("Fragment Crash");//1
		switch (getOption())
		{
		case 1: CrashPlayerLamp(selectedPlayer);
		}
		break;
#pragma endregion
#pragma region SUBMENU_SUBMENU_SETTINGS
	case SUBMENU_SETTINGS:
		Title("Settings");
		Submenu("Banners", SUBMENU_SUBMENU_SETTINGS_Banners);
		Submenu("Body", SUBMENU_SUBMENU_SETTINGS_Body);
		Submenu("Scroller", SUBMENU_SUBMENU_SETTINGS_Scroller);
		Submenu("Indicators", SUBMENU_SUBMENU_SETTINGS_Indicators);
		BoolOption("Sounds", menuSounds);
		BoolOption("Instructions", instructions);
		addCustomBoolOption("Left Sided", menuXCoord, 0.145f);
		addIntOption("Max Options", &maxOptions, 1, 20, false);
		switch (getOption())
		{
		case 5: menuSounds = !menuSounds; break;
		case 6: instructions = !instructions; break;
		case 7:
			if (menuXCoord == 0.145f)
			{
				menuXCoord = 0.845f;
				textXCoord = 0.76f;
			}
			else
			{
				menuXCoord = 0.145f;
				textXCoord = 0.06f;
			}
			break;
		}
		break;
	case SUBMENU_SUBMENU_SETTINGS_Banners:
		Title("Banners");
		addIntOption("Text Red", &bannerTextRed, 0, 255, true);
		addIntOption("Text Green", &bannerTextGreen, 0, 255, true);
		addIntOption("Text Blue", &bannerTextBlue, 0, 255, true);
		addIntOption("Text Opacity", &bannerTextOpacity, 0, 255, true);
		addIntOption("Text Font", &bannerTextFont, 0, 7, false);
		addIntOption("Rect Red", &bannerRectRed, 0, 255, true);
		addIntOption("Rect Green", &bannerRectGreen, 0, 255, true);
		addIntOption("Rect Blue", &bannerRectBlue, 0, 255, true);
		addIntOption("Rect Opacity", &bannerRectOpacity, 0, 255, true);
		break;
	case SUBMENU_SUBMENU_SETTINGS_Body:
		Title("Body");
		addIntOption("Text Red", &optionsRed, 0, 255, true);
		addIntOption("Text Green", &optionsGreen, 0, 255, true);
		addIntOption("Text Blue", &optionsBlue, 0, 255, true);
		addIntOption("Text Opacity", &optionsOpacity, 0, 255, true);
		addIntOption("Text Font", &optionsFont, 0, 7, false);
		addIntOption("Rect Red", &backgroundRed, 0, 255, true);
		addIntOption("Rect Green", &backgroundGreen, 0, 255, true);
		addIntOption("Rect Blue", &backgroundBlue, 0, 255, true);
		addIntOption("Rect Opacity", &backgroundOpacity, 0, 255, true);
		break;
	case SUBMENU_SUBMENU_SETTINGS_Scroller:
		Title("Scroller");
		addIntOption("Red", &scrollerRed, 0, 255, true);
		addIntOption("Green", &scrollerGreen, 0, 255, true);
		addIntOption("Blue", &scrollerBlue, 0, 255, true);
		addIntOption("Opacity", &scrollerOpacity, 0, 255, true);
		break;
	case SUBMENU_SUBMENU_SETTINGS_Indicators:
		Title("Indicators");
		addIntOption("Red", &indicatorRed, 0, 255, true);
		addIntOption("Green", &indicatorGreen, 0, 255, true);
		addIntOption("Blue", &indicatorBlue, 0, 255, true);
		addIntOption("Opacity", &indicatorOpacity, 0, 255, true);
		break;
#pragma endregion
	}
	resetVars();
	return true;
}

#pragma region GameExitOnFreeze_Thread
#define CELL_UTIL_PAD_MAX 7
static CellPadInfo2 sPadInfo2;
bool updatePadInfo()
{
	CellPadInfo2 pad_info2;
	int32_t cr = cellPadGetInfo2(&pad_info2);
	if (cr != CELL_PAD_OK) return false;

	sPadInfo2 = pad_info2;

	return true;
}
bool isConnected(uint8_t pad)
{
	if (pad >= CELL_UTIL_PAD_MAX) return false;
	if (pad >= sPadInfo2.max_connect) return false;

	return (sPadInfo2.port_status[pad] & CELL_PAD_STATUS_CONNECTED);
}
bool cellPadUtilIsConnected(uint8_t pad)
{
	if (!updatePadInfo()) {
		return false;
	}
	return isConnected(pad);
}
void GameExitOnFreeze(uint64_t gamecrashexit)// first test.. this is working flawlessly. the delay was definitely neccessary. game was unplayable without it..
{
	sleep(30000);// wait for Tiny Menu to finish
	while (true) {
		sleep(100);//delay that loop
		static int pad = -1;
		if (pad == -1) {
			for (int i = 0; i < CELL_UTIL_PAD_MAX; i++) {
				if (cellPadUtilIsConnected(i))
					pad = i;
			}
		}
		//CellPadUtilPress padInfo = cellPadUtilGetPressValue(pad);
		CellPadData tmppaddata;
		static CellPadData paddata;
		int32_t ret = cellPadGetData(pad == -1 ? 0 : pad, &tmppaddata);
		if (ret == CELL_PAD_OK && tmppaddata.len != 0) {
			paddata = tmppaddata;
		}
		int data = paddata.button[CELL_PAD_BTN_OFFSET_DIGITAL1];

		if ((data & CELL_PAD_CTRL_L1) && (data & CELL_PAD_CTRL_R1))
		{
			sys_process_exit(0);
		}
	}
}
#pragma endregion

#define NOP (0x60000000)

void Thread(uint64_t nothing)
{
	*(int*)0x12E7A78 = 0x4E800020;//gets rid of everything involving facebook
	char EUScriptBypass[] = { 0xB2, 0xEE, 0x8C, 0x4, 0xEE, 0xED, 0x5E, 0x8E, 0x1E, 0xF0, 0x8E, 0x96, 0xB2, 0xEE, 0x39, 0xC7, 0xEE, 0xED, 0x2A, 0xB5, 0x1E, 0xF0, 0x8E, 0x92, 0xEE, 0x8E, 0x8E, 0x8E };//encrypted
	for (int i = 0; i < sizeof(EUScriptBypass); i++)
		EUScriptBypass[i] = EUScriptBypass[i] ^ 0x8e;
	//jp script bypass: 3F E0 02 8A 63 FF 60 00 93 FE 00 18 3C 60 EC 23 60 63 CE 89 60 00 00 00 90 7E 00 1C
	write_process((void*)0x1316254, EUScriptBypass, 28);
	sleep(30000);
	g_Natives = (Native_s**)FindNativeTableAddress();
	eventFunction_special_Hook_setup();
	setuptriggerScriptEventHook();//this is actually stat get bool fix
	setup_SCRIPT_WORLD_STATE_EVENT_local();
	setupFreezeFix();
	setup_unk_0x5ECF955D_hook();
	*(volatile unsigned int*)(0x18AD2F4) = (int)eventHandlerDetour;// I don't remmeber why this is here
	setupScriptCountFreezeHook();//needed to keep here for anti-freeze
	setup_networkEventHandlerForStuffLikeKick__hook();
	eventHandlerDetourStart();
	joinsessionacceptfix();
	*changeModelPlayerId_ptr = -1;
	*GAME_AWARD_CHECK_BOOL = true;
	*ENTITY_BLOCKER_BOOL = true;
	*changeModelBoolValue_ptr = true;
	*shouldSpawnPeds = true;
	setupSub133D6EC();
	*(volatile unsigned int*)0x424970 = 0x48059631;//GET_PLAYER_INVINCIBLE other player check fix
	*(volatile int*)0x09B3AF8 = NOP;//.sabotage's
	*(volatile int*)0x0AA00C4 = 0x48000110;//.http://www.nextgenupdate.com/forums/grand-theft-auto-5/934185-gta-v-1-27-ps3-patch-information-downloads-etc-3.html#post7126812
	*(volatile int*)0x0AAB3E0 = NOP;//.post
	*(volatile unsigned int*)0x1358F08 = NOP;//relax hash patch
	*(volatile unsigned int*)0x1358EF8 = NOP;//kick hash patch
	*(volatile unsigned int*)0x1358EE8 = NOP;//explode patch  
	*(volatile unsigned int*)0x3B07B4 = NOP;//DELETE_ENTITY fix delete entity fix for script

	*(int*)0xA5672C = NOP; //Force SH
	*(int*)0x010CC8C = 0x4E800020; //fixed the invite thingy
	*(int*)0x009FBA00 = NOP; //FREEZE_V3_FIX
	*(int*)0x009FBBC8 = NOP; //PLAYER_V3_FIX_1
	*(int*)0x009FBBCC = NOP; //PLAYER_V3_FIX_2

	////start weather patch SET_WEATHER_TYPE_NOW_PERSIST
	*(volatile unsigned int*)0x10953F8 = NOP;
	*(volatile unsigned int*)0x10953A4 = NOP;
	*(volatile unsigned int*)0x3D3EB0 = NOP;

	PatchInJump(0x3E3A20, (int)Hook, false);
	sys_ppu_thread_exit(nothing);
}

extern "C" int PRX_ENTRY()
{
	sys_ppu_thread_t ThreadModuleID;
	sys_ppu_thread_t GameExitThreadID;
	sys_ppu_thread_create(&ThreadModuleID, Thread, 0, 10, 0x10, 0, "Menu Base");
	sys_ppu_thread_create(&GameExitThreadID, GameExitOnFreeze, 0, 10, 0x01, 0, "GameExitThreadFreeze");
	return SYS_PRX_RESIDENT;
}