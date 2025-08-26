bool FragmentCrash;
bool ClientBlockEvents[18];
bool ClientsModdedEboot[18];
bool disable_all_events = false;
Object Lampes = 0;

#define __ALWAYS_INLINE static inline __attribute__( ( always_inline ) )
#define __TDATA __attribute__((section(".tdata")))//crashes ugh
#define __NO_INLINE __attribute__((noinline))
#define __NAKED __attribute__ ((naked)) __attribute__((noinline))

int write_process(void* destination, const void* source, size_t size)
{
	system_call_4(905, (uint64_t)sys_process_getpid(), (uint64_t)destination, size, (uint64_t)source);
	return_to_user_prog(int);
}

bool Write_Global(int a_uiGlobalID, int a_uiValue)
{
	int Ptr = *(int*)((0x1E70374 - 0x04) + (((a_uiGlobalID / 0x40000) & 0x3F) * 4));
	if (Ptr != 0)
	{
		*(int*)(Ptr + ((a_uiGlobalID % 0x40000) * 4)) = a_uiValue;
		return true;
	}
	return false;
}

/*__ALWAYS_INLINE */void PatchInJumpAddr(uint64_t Address, int Destination, bool Linked)
{
	int FuncBytes[4];													// Use this data to copy over the address.
	Destination = *(volatile int*)Destination;									// Get the actual destination address (pointer to void).
	FuncBytes[0] = 0x3D600000 + ((Destination >> 16) & 0xFFFF);			// lis %r11, dest>>16
	if (Destination & 0x8000)											// if bit 16 is 1...
		FuncBytes[0] += 1;
	FuncBytes[1] = 0x396B0000 + (Destination & 0xFFFF);					// addi %r11, %r11, dest&OxFFFF
	FuncBytes[2] = 0x7D6903A6;											// mtctr %r11
	FuncBytes[3] = 0x4E800420;											// bctr
	if (Linked)
		FuncBytes[3] += 1;												// bctrl
	write_process((void*)Address, FuncBytes, 4 * 4);
}

void PatchInJump(int Address, int Destination)
{
	int FuncBytes[4];
	Destination = *(int*)Destination;
	FuncBytes[0] = 0x3D600000 + ((Destination >> 16) & 0xFFFF);
	if (Destination & 0x8000) FuncBytes[0] += 1;
	FuncBytes[1] = 0x396B0000 + (Destination & 0xFFFF);
	FuncBytes[2] = 0x7D6903A6;
	FuncBytes[3] = 0x4E800420;
	write_process((void*)Address, FuncBytes, 4 * 4);
}

void PatchInJump2(uint64_t Address, int Destination, bool Linked)
{
	int FuncBytes[4];													// Use this data to copy over the address.
	Destination = *(volatile int*)Destination;									// Get the actual destination address (pointer to void).
	FuncBytes[0] = (0x3D600000) + ((Destination >> 16) & 0xFFFF);			// lis %r11, dest>>16
	if (Destination & 0x8000)											// if bit 16 is 1...
		FuncBytes[0] += 1;
	FuncBytes[1] = (0x396B0000) + (Destination & 0xFFFF);					// addi %r11, %r11, dest&OxFFFF
	FuncBytes[2] = (0x7D6903A6);											// mtctr %r11
	FuncBytes[3] = (0x4E800420);											// bctr
	if (Linked)
		FuncBytes[3] += 1;												// bctrl
	write_process((void*)Address, FuncBytes, 4 * 4);
}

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

char global_temporary_buf[200];

#pragma region Protections n Shit


#define VALID_ADDR(x) ((unsigned int)(x) > 0x10000)
typedef unsigned long long ui64;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int ui32;
typedef int s32;
typedef unsigned char u8;
typedef uint64_t(*one_hook_function_call)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
#define TRAP() __asm("trap")
#define SC() __asm("sc")
#define TRAP_BYTES (0x7FE00008) 
#define SC_BYTES (0x44000002)
#define BIT_FROM_LEFT(x) (0x80000000>>x)
#define BIT_FROM_RIGHT(x) (1<<x)
#define B(address_jump_at, address_jump_to) (0x48000000 & ((address_jump_to-address_jump_at) & 0xFFFFFF))
#define BL(address_jump_at, address_jump_to) (B(address_jump_at, address_jump_to) + 1)
#define BA(address_jump_to) (B(0,address_jump_to) + 2)
#define BLA(address_jump_to) (B(0,address_jump_to) + 3)
#define MAX_B 0xffffff
//typedef ui64 (*fnptr)(...);
//template <typename RET>
//typedef RET (*fnptr)(...);
#define PLAYER_VALID(i) (VALID_ADDR(getCNetGamePlayer(i)))
char* getClassName(unsigned int classAddress);
struct ClassData;
struct CNonPhysicalPlayerData;
struct CPlayerInfo;
struct CNetGamePlayer;
struct GtaThread;
struct CGameScriptHandlerNetwork;
struct CGameScriptHandlerNetComponent;
struct CGameScriptId;
struct CObj;
struct CNetObj;
struct CFingerOfGodPresenceEvent;
class Global;
class Struct;
typedef CObj CPed;
struct ClassData {//this would be the 0x19...
	unsigned int base;

	unsigned int getClassDataAddress() {
		return (unsigned int)&base;
	}
	char* className() {
		return getClassName(getClassDataAddress());
	}
	//alternate us using the typedef fnptr and doing fnptr call(unsigned int offset)...
	template <typename T>
	T(*call(unsigned int offset))(...) {//currently untested
		unsigned int __opd_s = *(volatile unsigned int*)(getClassDataAddress() + offset);
		T(*func)(...) = (T(*)(...)) & __opd_s;
		return func;
	}
	/*template <typename RET>
	fnptr<RET> call(unsigned int offset) {
		unsigned int opd_s = *(volatile unsigned int*)(getClassDataAddress()+offset);
		fnptr<RET> func = fnptr&opd_s;
		return func;
	}*/
};
struct CNonPhysicalPlayerData {
	ClassData* classData;//0x0
	unsigned int unk1;//0x4
	unsigned int playerIndex;//0x8
};
#define PAD(x,s) char unk##x[s]
struct CPlayerInfo {//this is at offset 0xBD0 from entity class, such as CPed
	ClassData* classData;//0x0
	unsigned char unk1[0x4 * 3];//0x4
	char name[0x4 * 5];//0x10
	char region[0x4 * 2];//0x24
	PAD(2, 0x40 - 0x2C);//0x2C
	ui64 uuid;//0x40
	PAD(3, 0x160 - 0x48);//0x48
	CObj* cPed;//0x160  this is the CPed of the player
	//spoofed name is at 0x84 (0x10 + 0x74)
};
struct CNetGamePlayer {
	ClassData* classData;//0x0
	unsigned int unk1;//0x4
	CNonPhysicalPlayerData* nonPhysicalPlayerData;//0x8
	unsigned char unk2[0xC];//0xC
	unsigned int unk3;//0x18
	unsigned char unk4[0xD];//0x1C
	unsigned char playerIndex;//0x29   0 through 17 ya know
	unsigned char unk41[0x38 - 0x2A];//0x2A
	unsigned int team;//0x38
	unsigned int unk5;//0x3C
	CNetGamePlayer* myCNetgamePlayer;//0x40
	unsigned char unk6[0x4 * 3];//0x44
	CNetGamePlayer* myCNetgamePlayer1;//0x50
	unsigned char unk7[0x4 * 3];//0x54
	CNetGamePlayer* myCNetgamePlayer2;//0x60
	unsigned char unk8[0x4 * 5];//0x64
	CPlayerInfo* playerInfo;//0x78
	unsigned char unk9[0xF4];//0x7C
	unsigned char unk10[0x1];//0x170
	unsigned char rockstarDev;//0x171
	unsigned char rockstarQA;//0x172
	unsigned char isCheater;//0x173
	unsigned char unk12[0xFFFFFF];//0x174 just here to note that it's not at 0x174

	//offset 0xBE is crew name
	//offset 0xD7 is crew tag
	void* getWeirdNetInfo() {
		return classData->call<void*>(0x1C)(this);//this returns CPlayerInfo + 0x10
	}
};

template <typename T>
T(*call(unsigned int address, unsigned int toc = TOC))(...) {
	volatile opd_s opd = { address,toc };
	T(*func)(...) = (T(*)(...)) & opd;
	return func;
}
opd_s _0x12D137C_t = { 0x12D137C,TOC };
char* scriptEventDialogText;
opd_s snprintf$_stub = { /*0x14F9E1C*//*0x14FE110*/0x14FDCEC, TOC };
//int(*snprintf)(char * s, size_t n, const char * format, ...) = (int(*)(char*, size_t, const char*, ...))&(*snprintf$_stub);
int(*snprintf$)(char* s, size_t n, const char* format, ...) = (int(*)(char*, size_t, const char*, ...)) & (snprintf$_stub);
unsigned int (*_0x12D137C)(unsigned int r3, unsigned int senderData, unsigned int recieverData, unsigned int r6, unsigned int r7, unsigned int r8, unsigned int r9) = (unsigned int(*)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int)) & _0x12D137C_t;
struct eventArgumentData {
	unsigned char data[0xF];//this is an array, not of size 0xFFFFFFFF but doesn't matter
	unsigned int* getArr(unsigned int offset = 0) {
		return (unsigned int*)(&(data[offset]));
	}
	int getInt(int index) {
		return *(volatile int*)&(getArr()[index]);
	}
	unsigned int getUInt(int index) {
		return getArr()[index];
	}
	int* getpInt(int index) {
		return (int*)&(getArr()[index]);
	}
	unsigned int* getpUInt(int index) {
		return &(getArr()[index]);
	}
};
struct eventArgumentInfo {//this is r3
	eventArgumentData* data;
	//more data within the r3
};
#define TRAP() __asm("trap")
#define SC() __asm("sc")


enum EVENTS {
	OBJECT_ID_FREED_EVENT,
	OBJECT_ID_REQUEST_EVENT,
	ARRAY_DATA_VERIFY_EVENT,
	SCRIPT_ARRAY_DATA_VERIFY_EVENT,
	REQUEST_CONTROL_EVENT,
	GIVE_CONTROL_EVENT,
	WEAPON_DAMAGE_EVENT,
	REQUEST_PICKUP_EVENT,
	REQUEST_MAP_PICKUP_EVENT,
	GAME_CLOCK_EVENT,
	GAME_WEATHER_EVENT,
	RESPAWN_PLAYER_PED_EVENT,
	GIVE_WEAPON_EVENT,
	REMOVE_WEAPON_EVENT,
	REMOVE_ALL_WEAPONS_EVENT,
	VEHICLE_COMPONENT_CONTROL_EVENT,
	FIRE_EVENT,
	EXPLOSION_EVENT,
	START_PROJECTILE_EVENT,
	ALTER_WANTED_LEVEL_EVENT,
	CHANGE_RADIO_STATION_EVENT,
	RAGDOLL_REQUEST_EVENT,
	PLAYER_TAUNT_EVENT,
	PLAYER_CARD_STAT_EVENT,
	DOOR_BREAK_EVENT,
	SCRIPTED_GAME_EVENT,
	REMOTE_SCRIPT_INFO_EVENT,
	REMOTE_SCRIPT_LEAVE_EVENT,
	MARK_AS_NO_LONGER_NEEDED_EVENT,
	CONVERT_TO_SCRIPT_ENTITY_EVENT,
	SCRIPT_WORLD_STATE_EVENT,
	INCIDENT_ENTITY_EVENT,
	CLEAR_AREA_EVENT,
	NETWORK_REQUEST_SYNCED_SCENE_EVENT,
	NETWORK_START_SYNCED_SCENE_EVENT,
	NETWORK_UPDATE_SYNCED_SCENE_EVENT,
	NETWORK_STOP_SYNCED_SCENE_EVENT,
	GIVE_PED_SCRIPTED_TASK_EVENT,
	GIVE_PED_SEQUENCE_TASK_EVENT,
	NETWORK_CLEAR_PED_TASKS_EVENT,
	NETWORK_START_PED_ARREST_EVENT,
	NETWORK_START_PED_UNCUFF_EVENT,
	NETWORK_SOUND_CAR_HORN_EVENT,
	NETWORK_ENTITY_AREA_STATUS_EVENT,
	NETWORK_GARAGE_OCCUPIED_STATUS_EVENT,
	PED_CONVERSATION_LINE_EVENT,
	SCRIPT_ENTITY_STATE_CHANGE_EVENT,
	NETWORK_PLAY_SOUND_EVENT,
	NETWORK_STOP_SOUND_EVENT,
	NETWORK_BANK_REQUEST_EVENT,
	REQUEST_DOOR_EVENT,
	NETWORK_TRAIN_REQUEST_EVENT,
	NETWORK_TRAIN_REPORT_EVENT,
	NETWORK_INCREMENT_STAT_EVENT,
	MODIFY_VEHICLE_LOCK_WORD_STATE_DATA,
	REQUEST_PHONE_EXPLOSION_EVENT,
	REQUEST_DETACHMENT_EVENT,
	KICK_VOTES_EVENT,
	GIVE_PICKUP_REWARDS_EVENT,
	NETWORK_CRC_HASH_CHECK_EVENT,
	BLOW_UP_VEHICLE_EVENT,
	NETWORK_SPECIAL_FIRE_EQUIPPED_WEAPON,
	NETWORK_RESPONDED_TO_THREAT_EVENT,
	NETWORK_SHOUT_TARGET_POSITION,
	VOICE_DRIVEN_MOUTH_MOVEMENT_FINISHED_EVENT,
	PICKUP_DESTROYED_EVENT,
	UPDATE_PLAYER_SCARS_EVENT,
	NETWORK_CHECK_EXE_SIZE_EVENT,
	NETWORK_PTFX_EVENT,
	NETWORK_PED_SEEN_DEAD_PED_EVENT,
	REMOVE_STICKY_BOMB_EVENT,
	NETWORK_CHECK_CODE_CRCS_EVENT,
	INFORM_SILENCED_GUNSHOT_EVENT,
	PED_PLAY_PAIN_EVENT,
	CACHE_PLAYER_HEAD_BLEND_DATA_EVENT,
	REMOVE_PED_FROM_PEDGROUP_EVENT,
	NO_EVENT,
	REPORT_CASH_SPAWN_EVENT,
	EVENT_LIST_SIZE//always keep this one last
};

struct GtaThread {
	ClassData* classData;//0x0
	unsigned int threadID;//0x4
	unsigned int nameHash;//0x8
	//unsigned char unk1[0x5C];//0xC
	PAD(0, 0x54 - 0xC);//0xC
	void* localDataPointer;//0x54
	PAD(1, 0x68 - 0x58);//0x58
	char threadName[0x4 * 6];//0x68
	//30CGameScriptHandlerNetComponent is 0xAC
	/*
	virtual void unkfunc1();//0x0
	virtual void unkfunc2();//0x4
	virtual void unkfunc3();//0x8
	virtual void unkfunc4();//0xC
	virtual void unkfunc5();//0x10
	virtual void terminate_thread();//0x14
	*/

	void setLocal(int local, int value) {
		if (VALID_ADDR(localDataPointer))
			*(int*)((int)localDataPointer + (local * 4)) = value;
	}
	void terminate() {
		//call<void>(0x46D6F8)(&classData);
		classData->call<int>(0x14)(this);
		//terminate_thread();//I wonder if this will work at all hmm
	}

};
struct CGameScriptId {
	ClassData* classData;//0x0
	unsigned int unk1;
	char scriptName[0x4 * 0x8];//max size, but might be less
};
struct CGameScriptHandlerNetwork {
	ClassData* classData;//0x0
	unsigned char unk1[0x8];//0x4
	GtaThread* gtaThread;//0xC
	unsigned char unk2[0x14];//0x10
	CGameScriptHandlerNetComponent* cGameScriptHandlerNetComponentSyncOne;//0x24   this one is used in CGameScriptHandlerNetComponent__setMemorySyncPlayers and CGameScriptHandlerNetComponent__setMemorySyncHost as r3
	unsigned char unk3[0x30];//0x28
	CGameScriptHandlerNetComponent* cGameScriptHandlerNetComponent;//0x58
	unsigned char unk4[0x10];//0x5C
	CGameScriptId cGameScriptId;//0x6C         //0x38 - //this may be bigger in size, unsure 
};
struct CGameScriptHandlerNetComponent {//this is used for setting memory in script to be shared
	ClassData* classData;//0x0
	CGameScriptHandlerNetwork* cGameScriptHandlerNetwork;//0x4
	unsigned int unk1;//0x8  -- used in some places
	//0x34 is a cnetgameplayer
	int getHost() {
		unsigned int unkStruct = *(unsigned int*)((unsigned int)this + 0x1C);
		if (unkStruct == 0)
			return -1;
		CNetGamePlayer* p = (CNetGamePlayer*)*(int*)(unkStruct + 0x8);
		return p->playerIndex;
	}
};
struct CNetObj_CSyncData {//N10CNetObjPed12CPedSyncDataE
	ClassData* classData;//0x0

};
struct CNetBlenderPed {
	ClassData* classData;//0x0
};
struct CNetObj {
	ClassData* classData;//0x0
	unsigned short unk;//0x4
	unsigned short netID;//0x6
	//0x8 is CNetworkSyncData, but not a pointer to it. like *(int*)(this+0x8) = the classData for CNetworkSyncData aka 0x018F84B8
	//you can use A076C0 getCNetGamePlayerFromCNetObjPlayer to get the cnetgamme player for a cnetobj
	//unsigned char unk1[0x4*7];//0x8
	ClassData* N4rage18CNetworkSyncDataULILj18EEE;//0x8
	CNetObj_CSyncData* syncData;//0xC
	PAD(0, 0x24 - 0x10);//0x10
	unsigned int ownerData;//0x24
	unsigned int unk2;//0x28
	CObj* cObj;//0x2C - CPed...
	CNetBlenderPed* cNetBlenderPed;//0x30
	PAD(3, 0x374 - 0x34);//0x34
	short netID2;//0x374 used in other places, different than netID
	int getCurrentOwner() {//0x25
		int data = ownerData & 0x00FF0000;
		data = data >> 16;
		return data;
	}
	bool isCurrentOwner() {//0x27
		int data = ownerData & 0x000000FF;
		return data == 0;//data should be 0 or 1, 0 if I am owner.... unless I am mistaken and this is the same as 0x25
	}
	//this is important too, just not got stuff in it yet
};
#pragma pack(1)


struct CGamePlayerBroadcastDataHandler_Remote {//size of 0xF8
	//There is a pool of these at 0x1CF7318, max size of 000001F4, entry size of 000000F8
	ClassData* classData;//0x0
	CGamePlayerBroadcastDataHandler_Remote* next;//0x4
	CGamePlayerBroadcastDataHandler_Remote* previous;//0x8
	PAD(1, 0x5E - 0xC);//0xC
	short maxSize;//0x5E  this is the max size it can be that iis shared
	PAD(15, 0x70 - 0x60);
	int* pointerToDataSyncLocation;//0x70
	PAD(2, 0xA0 - 0x74);//0x74
	unsigned int sizeOfSyncData;//0xA0   modifyy this on host broadcast to be smaller than it should be and it can cause a crash
	PAD(3, 0xB0 - 0xA4);//0xA4
	unsigned int affectedPlayerId;//0xB0
	unsigned int unkValue131234;//0xB4   this looks like a boolean
	unsigned int currentNumberWeird;//0xB8    this value is shared. Like if you use the player sync this value will be used 18 times
	CGameScriptId cGameScriptId;//0xBC
	PAD(4, 0x130 - (0xBC + sizeof(CGameScriptId/*should be 0x28*/)));//sizeof(CGameScriptId/*should be 0x28*/)
	char scriptName[7 * 4];//0x130 idk the size of it, I just know it's at 0x130
	//unsure after this because idk the size of CGameScriptId
	unsigned int getAddressOfCopiedOverData() {
		return *(unsigned int*)((unsigned int)this + 0xD0);
	}
};
struct CGamePlayerBroadcastDataHandler_Local : CGamePlayerBroadcastDataHandler_Remote {};//size of 0x164 according to address 0x130C858
struct CGameHostBroadcastDataHandler : CGamePlayerBroadcastDataHandler_Remote {};//basically the same as this, but the important ones are pointerToDataSyncLocation and 
#pragma pack(4)
struct phInstGta {
	ClassData* classData;//0x0
};
struct CObjModelInfo {
	ClassData* classData;//0x0
	PAD(1, 0xC - 0x4);//0x4
	unsigned int modelHash;//0xC
	PAD(2, 0x20 - 0x10);//0x10
	Vector3 modelDimensionMin;//0x20
	PAD(3, 0x30 - 0x2C);//0x2C
	Vector3 modelDimensionMax;//0x30
	PAD(4, 0x160 - 0x3C);//0x3C
	//0x6B is like 5 if model is a vehicle... idk lmao
	char modelName[0x4];//0x160 is where it starts but idk where it ends
	PAD(5, 0x1B8 - 0x164);//0x164
	unsigned int modelType;//0x1B8
};
struct CPedDrawHandler {
	ClassData* classData;//0x0
};
struct CPedInventory {
	ClassData* classData;//0x0
};
struct CWeaponInfo {
	ClassData* classData;//0x0
};
struct CPedWeaponManager {
	ClassData* classData;//0x0
	PAD(0, 0x4);//0x4
	CPed* unkCPed;//0x8
	unsigned int unkValue;//0xC
	CWeaponInfo* cWeaponInfo;//0x10
};
struct CObj {//getEntityFromIndex, entityToIndex, CPed...

	//byte at 0x6DC contains the bit for visibility at insrwi    r3, r31, 1,29

	ClassData* classData;//0x0
	unsigned char unk[0xC];//0x4
	CObjModelInfo* modelInfo;//0x10
	unsigned int unk_bitset;//0x14    the first byte of this has values, and 3 is checks in delete entity
	unsigned char unk1[0x4];//0x18
	phInstGta* unk_phInstGta;//0x1C
	unsigned char unk2[0x8];//0x20
	CPedDrawHandler* cPedDrawHandler;//0x28
	unsigned char unk3[0x20];//0x2C  //used to be 0x10 of size but realized I fucked up
	CNetObj* cNetObj;//0x4C  Player associated with it
	unsigned char unk4[0x10];//0x50
	ClassData* classDataForStartOfOtherClass;//0x60
	unsigned char unk5[0x50];//0x64
	unsigned int proofsBitset;//0xB4  //0xA4 is what it shows though
	unsigned char proofsBitsetByte;//0xB8
	unsigned char unk6[3];//filling up the rest of that
	unsigned char unk7[0xB4];//0xBC
	float health;//0x170
	float maxHealth;//0x174
	unsigned char unk8[0xA58];//0x178
	CPlayerInfo* cPlayerInfo;//0xBD0  This CObj can be refernced back through this struct
	CPedInventory* cPedInventory;//0xBD4
	CPedWeaponManager* cPedWeaponManager;//0xBD8

	//0xE9C is the vehicle they are in when a ped

};

CObj* getMyCPed() { return call<CObj*>(0x1117978)(); };

bool keepFreemodeScriptToSelf = true;

ui64 sub_483A58_detour(CGameScriptHandlerNetComponent* r3, CNetGamePlayer* r4) {
	ui64 ret = 0;

	printf("A %s\n", r3->cGameScriptHandlerNetwork->gtaThread->threadName);
	bool isfr = r3->cGameScriptHandlerNetwork->gtaThread->nameHash == 0xC875557D;
	if (keepFreemodeScriptToSelf && isfr) {
		printf("Freemode script migrate requested A\n");
	}
	else {
		ret = call<ui64>(0x483A58)(r3, r4);
	}
	return ret;
}

ui64 CGameScriptHandlerNetComponent_migrateToCNetGamePlayer_detour(CGameScriptHandlerNetComponent* r3, CNetGamePlayer* r4) {
	ui64 ret = 0;
	printf("B %s\n", r3->cGameScriptHandlerNetwork->gtaThread->threadName);
	bool isfr = r3->cGameScriptHandlerNetwork->gtaThread->nameHash == 0xC875557D;
	if (keepFreemodeScriptToSelf && isfr) {
		printf("Freemode script migrate requested B\n");
	}
	else {
		ret = call<ui64>(0xA57F28)(r3, r4);
	}
	return ret;
}

void setupAntiFreemodeScriptTransfer() {
	*(ui64*)(0x1C2F558) = *(ui64*)((int)sub_483A58_detour);
	*(ui64*)(0x1C52440) = *(ui64*)((int)CGameScriptHandlerNetComponent_migrateToCNetGamePlayer_detour);
}
GtaThread* freemodeScriptGtaThread = 0;
CGameScriptHandlerNetwork* freemodeScriptCGameScriptHandlerNetwork = 0;
ui64 CGameScriptHandlerNetComponent_msgScriptHostRequest(CGameScriptHandlerNetComponent* cGameScriptHandlerNetComponent);
CNetGamePlayer* getCNetGamePlayer(int player);//0x47E00C
CObj* getCObjFromIndex(int entity);//getEntityFromIndex 0xA552E0
int entityToIndex(CObj* entityAddress);//0x474054 aka 0xA551A4
GtaThread* getCurrentGtaThread() { return call<GtaThread*>(0x9B82DC)();/*return ((GtaThread*(*)())0x9B82DC)();*/ }
GtaThread* getGtaThreadById(int id) { return call<GtaThread*>(0x9B80DC)(id);/*return ((GtaThread*(*)(int))0x9B80DC)(id);*/ };
CFingerOfGodPresenceEvent* globalCFingerOfGodPresenceEvent = (CFingerOfGodPresenceEvent*)0x225A3E8;
unsigned int getG_CGameArrayMgr() { return call<unsigned int>(0x9F8E20)();/*return ((unsigned int(*)())0x9F8E20)();*/ }
unsigned int joaat(char* text, int r4 = 0) { return call<unsigned int>(0xAE580C)(text, r4); };
unsigned int getMyPlayerNetworkData() { return call<unsigned int>(0x12EF35C)(); };
CObj* getPlayerCPedByIndex(int index) { return call<CObj*>(0x47DFA0)(index); };
void calculatePlayerPosition(float realCoords[3], float* sectorX, float* sectorY, float* sectorZ, float segmentPos[3]) { call<int>(0x1344108)(realCoords, sectorX, sectorY, sectorZ, segmentPos); };
CPlayerInfo* getMyCPlayerInfo() { return call<CPlayerInfo*>(0x36CBE4)(); };
char* getMyPSNName() { return call<char*>(0x12ED734)(); };
CNetGamePlayer* getCNetGamePlayer(int player) {//CEA55F4C  just 0x47E00C is the address... 0x82918F38 on xbox
	opd_s getCNetGamePlayer_t = { 0x47E00C,TOC };//didn't change
	unsigned int (*getCNetGamePlayer_1)(int entity, int one) = (unsigned int(*)(int, int)) & getCNetGamePlayer_t;
	return (CNetGamePlayer*)getCNetGamePlayer_1(player, 1);
}
opd_s sub_12EF35C_t = { 0x12EF35C,TOC };
unsigned int(*sub_12EF35C)() = (unsigned int(*)()) & sub_12EF35C_t;

CNetGamePlayer* getCNetGamePlayer2(int player) {//CEA55F4C  just 0x47E00C is the address... 0x82918F38 on xbox
	opd_s getCNetGamePlayer_t = { 0x47E00C,TOC };//didn't change
	unsigned int (*getCNetGamePlayer_1)(int entity, int one) = (unsigned int(*)(int, int)) & getCNetGamePlayer_t;
	return (CNetGamePlayer*)getCNetGamePlayer_1(player, 1);
}
ui64 getHostUUID() {
	return *(ui64*)(*(int*)(*(int*)0x1CF72C4 + 0x40) + 0x1EB8);
}
int getHostID() {
	ui64 hostUUID = getHostUUID();
	for (int i = 0; i < 18; i++) {
		CNetGamePlayer* p = getCNetGamePlayer2(i);
		if (VALID_ADDR(p)) {
			CPlayerInfo* info = p->playerInfo;
			if (VALID_ADDR(info)) {
				if (info->uuid == hostUUID) {
					return i;
				}
			}
		}
	}
	return -1;
	//return *(int*)(*(int*)0x1CF72C4 + 0x98);
}
void disconKick(int player) {
	/*encryptFunctionStart_quick(disconKick, 200);*/
	//startNetLog();
	if (getHostID() == player) {
		//PRINT("~r~Cannot kick host!");
		return;
	}
	if (call<int>(0x9F8268) == 0) {
		//printf("ISSUE HERE\n");
		return;
	}
	int cnet = (int)getCNetGamePlayer2(player);
	if (cnet/*unkval*/ == 0) {
		//printf("INVALID CNET\n");
		return;
	}
	call<int>(0x1340964)(*(int*)0x1CF72BC/*CNetworkPlayerMgr*/, cnet/*unkval*/);//calls 0x12F3D50 like above + some more
}
#pragma endregion

CGameScriptHandlerNetwork* getCurrentCGameScriptHandlerNetwork() { return call<CGameScriptHandlerNetwork*>(0x47DEC4)();/*return ((CGameScriptHandlerNetwork *(*)())0x47DEC4)();*/ };

bool EVENT_HANDLE_DEFAULT(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	return false;
}

bool disableAllScriptEvents = false;
bool disableModderScriptEvents = true;
bool moneyProtection = true;
//bool teleportProtectionEnabled = true;
//char scriptEventDialogText[100];
bool SCRIPTED_GAME_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	//	unsigned int addressOfArgs = *(volatile unsigned int*)r3 + 0x4;  //r3+10*0x4;  there is an unknown value for the first arg in the list
	unsigned int* args = eventData->getArr(0x4);
	unsigned int argCount = eventData->getUInt(0) / 4;
	char* senderName = sender->playerInfo->name;
	int senderPlayerId = sender->nonPhysicalPlayerData->playerIndex;
	printf("Got scripted game event: %s event id: %i, player: %i, args: %i %i %i %i\n", senderName, args[0], args[1], args[2], args[3], args[4], args[5]);

	char* scriptEventDialogText = global_temporary_buf;
	switch (args[0])
	{
	case 0x2:
		switch (args[2])
		{
		case 0x35:
			//this is kick player
			snprintf$(scriptEventDialogText, 100, "%s tried to ~r~kick~w~ you!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x34:
			//this is fake leave
			snprintf$(scriptEventDialogText, 100, "%s tried to make you ~r~fake leave~w~!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x2e:
			//this is reset view
			snprintf$(scriptEventDialogText, 100, "%s tried to reset your view!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		}
		break;
	case 0xD8:
		//this is give rp
		snprintf$(scriptEventDialogText, 100, "%s tried to give you %i rp!", senderName, args[2]);
		ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
		//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
		print2(scriptEventDialogText, 5000);
		//*(volatile int*)(addressOfArgs+0x8) = 0;//rp amount
		args[0] = 0;
		//return 0;
		disableAllScriptEvents = true;
		break;
	case 0xDA: //0xDB //219
		//Write_Global(262145+4812,0);//set the amount to zero instead of returning
		snprintf$(scriptEventDialogText, 100, "%s tried to give you ~g~money~w~!", senderName);
		ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
		//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
		print2(scriptEventDialogText, 2000);
		//return 0;
		args[0] = 0;
		disableAllScriptEvents = true;
		break;
	case 0xDB:
		//Write_Global(262145+4812,0);//set the amount to zero instead of returning
		snprintf$(scriptEventDialogText, 100, "%s tried to give you ~g~money~w~!", senderName);
		ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
		//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
		print2(scriptEventDialogText, 2000);
		//return 0;
		args[0] = 0;
		disableAllScriptEvents = true;
		break;
	case 0x3A:
		args[0] = 0;
		snprintf$(scriptEventDialogText, 100, "%s tried to set a ~b~Bounty~w~ on you.", senderName);
		print2(scriptEventDialogText, 2000);
		break;
	case 0x1B0: //Idk rizzex got frozen after getting this event
		snprintf$(scriptEventDialogText, 100, "%s tried to ~r~freeze~w~ you with ~y~invalid script args.", senderName);
		print2(scriptEventDialogText, 2000);
		args[0] = 0;
		disableAllScriptEvents = true;
		break;
	case 0x23:
		args[0] = 0;
		snprintf$(scriptEventDialogText, 100, "%s Tried To Activate ~y~Broadcast App", senderName);
		print2(scriptEventDialogText, 2000);
		break;
	case 0x24:
		args[0] = 0;
		snprintf$(scriptEventDialogText, 100, "%s Tried To Deactivate ~y~Broadcast App", senderName);
		print2(scriptEventDialogText, 2000);
		break;
	case 0x1E:
		//This is play sound
		snprintf$(scriptEventDialogText, 100, "%s tried to play a sound on you.", senderName);
		print2(scriptEventDialogText, 2000);
		args[0] = 0;
		break;
	case 0x1E9: //This is play sound with a sound id
		//This is play sound with a sound id
		snprintf$(scriptEventDialogText, 100, "%s tried to play a sound on you with sound id %i.", senderName, args[2]);
		print2(scriptEventDialogText, 2000);
		args[0] = 0;
		break;
	case 312:
		args[0] = 0;//this is pay hospital bill
		snprintf$(scriptEventDialogText, 100, "%s tried to make u pay hospital bill!", senderName);
		print2(scriptEventDialogText, 2000);
		//IlIlITeslaIlIlI event id: 312, player: 0, args: 1000000 0 1614467072 17
		break;
	case 202:
		snprintf$(scriptEventDialogText, 100, "%s tried to use ~r~RCE ~w~on you", senderName);
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		break;
	case 66:
		snprintf$(scriptEventDialogText, 100, "%s tried to use ~r~RCE ~w~on you", senderName);
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		break;
	case 318:
		snprintf$(scriptEventDialogText, 100, "%s tried to use ~r~RCE ~w~on you", senderName);
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		break;
	case 20:
		snprintf$(scriptEventDialogText, 100, "%s tried to use ~r~RCE ~w~on you", senderName);
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		break;
	case 328:
		snprintf$(scriptEventDialogText, 100, "%s tried to use ~r~RCE ~w~on you", senderName);
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		break;
	case 290:
		disableAllScriptEvents = true;
		break;
	case 317:
		snprintf$(scriptEventDialogText, 100, "%s tried to use ~r~RCE ~w~on you", senderName);
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		break;
	case 0x187198C:
		args[0] = 0;
		break;
	case 16:
		snprintf$(scriptEventDialogText, 100, "%s tried to ~r~freeze~w~ you with ~y~invaild weather args!", senderName); //SH Freeze Notify
		print2(scriptEventDialogText, 2000);
		disableAllScriptEvents = true;
		args[0] = 0;
		break;
	case 0x16C:
		snprintf$(scriptEventDialogText, 100, "%s tried to force you into their apartment!", senderName);
		print2(scriptEventDialogText, 5000);
		//return 0;
		args[0] = 0;
		disableAllScriptEvents = true;
		break;
	case 55:
		snprintf$(scriptEventDialogText, 100, "%s tried to kick you from your car!", senderName);
		print2(scriptEventDialogText, 5000);
		args[0] = 0;
		break;
	case 0x3:
		switch (args[2])
		{
		case 0x14:
			snprintf$(scriptEventDialogText, 100, "%s tried to force you into multiplayer intro cutscene!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x3A:
			//flight school
			snprintf$(scriptEventDialogText, 100, "%s tried to force you into multiplayer intro flight school!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x37:
			snprintf$(scriptEventDialogText, 100, "%s tried to force you to join a job!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x36:
			snprintf$(scriptEventDialogText, 100, "%s tried to force you to join a job!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x38:
			snprintf$(scriptEventDialogText, 100, "%s tried to force you to join a job!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		case 0x35:
			snprintf$(scriptEventDialogText, 100, "%s tried to force you to join a job!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
			break;
		}
		break;
	case 0x98:
		args[0] = 0;
		break;
	case 0x29:
		args[0] = 0;
		break;
	case 0x1F:
		args[0] = 0;
		break;

	}
	if (args[0] = 292)
	{
		if ((args[2] == 292 && args[3] == 292) || (args[3] == 292))
		{
			snprintf$(scriptEventDialogText, 100, "%s tried to fake leave you!", senderName);
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", senderPlayerId);
			//PlayerMods::notify("~g~Lexicon Protection\n~y~www.lexicongta.com", senderPlayerId);
			//testTheWeirdFunctionCheck(senderPlayerId);
			args[0] = 0;
			disableAllScriptEvents = true;
		}
	}
	if (args[0] = 150) {
		if ((args[2] == 255 && args[3] == 255) || (args[3] == 88)) {
			snprintf$(scriptEventDialogText, 100, "%s tried to fake leave you!", senderName);//this is actually stats
			ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
			//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
			print2(scriptEventDialogText, 5000);
			//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", senderPlayerId);

			//testTheWeirdFunctionCheck(senderPlayerId);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
		}
	}
	if (args[2] == 55)
	{
		snprintf$(scriptEventDialogText, 100, "%s tried to Crash you", senderName);
		ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] = true; //Original
		//attackerarray[sender->nonPhysicalPlayerData->playerIndex] = true;
		print2(scriptEventDialogText, 5000);
		args[0] = 0;
		disableAllScriptEvents = true;
	}
	/*if (args[0] = 150) {
		if ((args[2] == 255 && args[3] == 255) || (args[3] == 88)) {
			snprintf$(scriptEventDialogText,100,"%s tried to fake leave you!",senderName);//this is actually stats
			print2(scriptEventDialogText,5000);
			//return 0;
			args[0] = 0;
			disableAllScriptEvents = true;
		}
	}*/
	if (args[0] != 2027)//this is the one I know I need to receive, so don't wanna calcel this one on accident
	{
		if (disableAllScriptEvents)
			args[0] = 0;//just disable them completely the game functions fine without them
		if (ClientsModdedEboot[sender->nonPhysicalPlayerData->playerIndex] == true) {
			if (disableModderScriptEvents) {
				args[0] = 0;
			}
		}
	}
	return true;
}
bool NETWORK_INCREMENT_STAT_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	char* senderName = sender->playerInfo->name;
	int senderPlayerId = sender->nonPhysicalPlayerData->playerIndex;

	unsigned int* statHash = eventData->getpUInt(0);
	int* statValue = eventData->getpInt(1);
	char* scriptEventDialogText = global_temporary_buf;
	snprintf$(scriptEventDialogText, 200, "%s tried to set stat 0x%X with value 0x%X", senderName, *statHash, *statValue);
	print2(scriptEventDialogText, 5000);
	printf("%s: hash 0x%X value 0x%X %i\n", senderName, *statHash, *statValue, *statValue);
	*statHash = 0;//stat name
	*statValue = 0;//stat value
	return true;
}
bool NETWORK_REQUEST_SYNCED_SCENE_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	/*printf("\nStart synced scene:\n");
	printf("Sender: %s\n",sender->playerInfo->name);
	printf("Data: ");
	for (int i = 0; i < 12; i++) {
		printf("%X ",eventData->getUInt(i));
	}
	printf("\n");*/
	return false;
}
bool GAME_WEATHER_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	char* senderName = sender->playerInfo->name;
	int senderPlayerId = sender->nonPhysicalPlayerData->playerIndex;

	char* scriptEventDialogText = global_temporary_buf;

	/*unsigned int* arg1 = eventData->getpUInt(0 / 6);
	int arg2 = eventData->getInt(0 / 6);*/
	int* arg = eventData->getpInt(0 / 6); //eventData->getpInt(0 / 6);
	//unsigned int arg4 = eventData->getUInt(0 / 6);

	if (*arg == -134217728)
	{
		snprintf$(scriptEventDialogText, 200, "%s tried to ~r~blackscreen ~w~you!", senderName);
		print2(scriptEventDialogText, 4000);
		printf("%s tried to blackscreen you: %i\n", senderName, *arg);
		//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", senderPlayerId);
		//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", senderPlayerId);
		//PlayerMods::notify("~g~Lexicon Protection\n~y~www.lexicongta.com", senderPlayerId);
		*arg = 0;
	}
	else if (*arg == -268435440 || *arg == -268435456)
	{
		snprintf$(scriptEventDialogText, 200, "%s is trying to ~r~freeze ~w~you!", senderName);
		print2(scriptEventDialogText, 4000);
		printf("%s tried to freeze you: %i\n", senderName, *arg);
		//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", senderPlayerId);
		//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", senderPlayerId);
		//notify("~g~Lexicon Protection\n~y~www.lexicongta.com", senderPlayerId);
		*arg = 0;
	}
	else
	{
		snprintf$(scriptEventDialogText, 200, "%s tried to change your ~r~weather~w~!", senderName);
		print2(scriptEventDialogText, 3000);
		*arg = 0;
	}
	//printf("[%s] [1 = 0x%X] [2 = 0x%X] [3 = 0x%X] [4 = 0x%X] [5 = 0x%X] [6 = 0x%X]\n",scriptEventDialogText,eventData->getUInt(0),eventData->getUInt(1),eventData->getUInt(2),eventData->getUInt(3), eventData->getUInt(4), eventData->getUInt(5), eventData->getUInt(6));
	return true;//set to false to make it disabled
}

bool GAME_CLOCK_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	char* senderName = sender->playerInfo->name;
	int senderPlayerId = sender->nonPhysicalPlayerData->playerIndex;

	//snprintf$(scriptEventDialogText,sizeof(scriptEventDialogText),"%s tried to change your time!",senderName);
	//print2(scriptEventDialogText,5000);
	//printf("%s 0x%X 0x%X 0x%X 0x%X\n",scriptEventDialogText,eventData->getUInt(0),eventData->getUInt(1),eventData->getUInt(2),eventData->getUInt(3));
	return false;//disable the event set to false
}

bool GIVE_PICKUP_REWARDS_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	//this is for one of semjases new freezes
	char* senderName = sender->playerInfo->name;
	int senderPlayerId = sender->nonPhysicalPlayerData->playerIndex;
	//char buf[100];
	//snprintf(buf, sizeof(buf), "~r~%s tried to freeze you!");
	//print(buf);
	return false;//disable the event set to false
}

void hexticForceKick(int player);
bool KICK_VOTES_EVENT_HANDLE(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData) {
	//this is for one of semjases new freezes
	char* senderName = sender->playerInfo->name;
	int senderPlayerId = sender->nonPhysicalPlayerData->playerIndex;
	return false;//disable the event set to false
}

struct EVENT_PROTECTION_STRUCT {
	bool (*func)(CNetGamePlayer* sender, CNetGamePlayer* receiver, eventArgumentData* eventData);
};
bool eventProtectionsBool[EVENT_LIST_SIZE];
EVENT_PROTECTION_STRUCT eventProtectionsFunctions[EVENT_LIST_SIZE];
void initEventProtectionsFunctions() {
	//initiate all with default handle
	for (int i = EVENT_LIST_SIZE - 1; i >= 0; i--) {
		eventProtectionsFunctions[i].func = EVENT_HANDLE_DEFAULT;
	}
	//set out few special ones
	eventProtectionsFunctions[SCRIPTED_GAME_EVENT].func = SCRIPTED_GAME_EVENT_HANDLE;
	eventProtectionsFunctions[NETWORK_INCREMENT_STAT_EVENT].func = NETWORK_INCREMENT_STAT_EVENT_HANDLE;
	eventProtectionsFunctions[NETWORK_REQUEST_SYNCED_SCENE_EVENT].func = NETWORK_REQUEST_SYNCED_SCENE_EVENT_HANDLE;
	eventProtectionsFunctions[GAME_WEATHER_EVENT].func = GAME_WEATHER_EVENT_HANDLE;
	eventProtectionsFunctions[GAME_CLOCK_EVENT].func = GAME_CLOCK_EVENT_HANDLE;
	eventProtectionsFunctions[GIVE_PICKUP_REWARDS_EVENT].func = GIVE_PICKUP_REWARDS_EVENT_HANDLE;
	eventProtectionsFunctions[KICK_VOTES_EVENT].func = KICK_VOTES_EVENT_HANDLE;

	//set some to be on by default
	eventProtectionsBool[SCRIPTED_GAME_EVENT] = true;
	eventProtectionsBool[NETWORK_INCREMENT_STAT_EVENT] = true;
	eventProtectionsBool[REPORT_CASH_SPAWN_EVENT] = true;
	eventProtectionsBool[NETWORK_PTFX_EVENT] = true;
	eventProtectionsBool[KICK_VOTES_EVENT] = true;
	eventProtectionsBool[NETWORK_CLEAR_PED_TASKS_EVENT] = true;
	eventProtectionsBool[NETWORK_REQUEST_SYNCED_SCENE_EVENT] = true;
	//eventProtectionsBool[NETWORK_START_SYNCED_SCENE_EVENT] = true;
	//eventProtectionsBool[NETWORK_UPDATE_SYNCED_SCENE_EVENT] = true;
	//eventProtectionsBool[NETWORK_STOP_SYNCED_SCENE_EVENT] = true;
	eventProtectionsBool[REQUEST_CONTROL_EVENT] = true;//dis for when other people request control of your shit
	eventProtectionsBool[REMOVE_WEAPON_EVENT] = true;
	eventProtectionsBool[REMOVE_ALL_WEAPONS_EVENT] = true;
	eventProtectionsBool[EXPLOSION_EVENT] = true;
	eventProtectionsBool[START_PROJECTILE_EVENT] = true;
	eventProtectionsBool[ALTER_WANTED_LEVEL_EVENT] = true;
	eventProtectionsBool[GAME_WEATHER_EVENT] = true;
	eventProtectionsBool[GAME_CLOCK_EVENT] = true;
	eventProtectionsBool[NETWORK_SPECIAL_FIRE_EQUIPPED_WEAPON] = true;//block the weapon freeze? This was freeze on joiin from guy
	eventProtectionsBool[GIVE_PICKUP_REWARDS_EVENT] = true;//block the new semjases freeze
	eventProtectionsBool[NO_EVENT] = true;
	eventProtectionsBool[OBJECT_ID_FREED_EVENT] = true;
	eventProtectionsBool[OBJECT_ID_REQUEST_EVENT] = true;
	eventProtectionsBool[ARRAY_DATA_VERIFY_EVENT] = true;
	eventProtectionsBool[SCRIPT_ARRAY_DATA_VERIFY_EVENT] = true;
	eventProtectionsBool[WEAPON_DAMAGE_EVENT] = true;
	eventProtectionsBool[REQUEST_PICKUP_EVENT] = true;
	eventProtectionsBool[GIVE_WEAPON_EVENT] = true;
	eventProtectionsBool[FIRE_EVENT] = true;
	eventProtectionsBool[EXPLOSION_EVENT] = true;
	eventProtectionsBool[CHANGE_RADIO_STATION_EVENT] = true;
	eventProtectionsBool[RAGDOLL_REQUEST_EVENT] = true;
	eventProtectionsBool[PLAYER_TAUNT_EVENT] = true;
	eventProtectionsBool[PLAYER_CARD_STAT_EVENT] = true;
	eventProtectionsBool[DOOR_BREAK_EVENT] = true;
	eventProtectionsBool[REMOTE_SCRIPT_INFO_EVENT] = true;
	eventProtectionsBool[REMOTE_SCRIPT_LEAVE_EVENT] = true;
	eventProtectionsBool[MARK_AS_NO_LONGER_NEEDED_EVENT] = true;
	eventProtectionsBool[CONVERT_TO_SCRIPT_ENTITY_EVENT] = true;
	eventProtectionsBool[SCRIPT_WORLD_STATE_EVENT] = true;
	eventProtectionsBool[INCIDENT_ENTITY_EVENT] = true;
	eventProtectionsBool[CLEAR_AREA_EVENT] = true;
	eventProtectionsBool[NETWORK_START_SYNCED_SCENE_EVENT] = true;
	eventProtectionsBool[NETWORK_UPDATE_SYNCED_SCENE_EVENT] = true;
	eventProtectionsBool[NETWORK_STOP_SYNCED_SCENE_EVENT] = true;
	eventProtectionsBool[GIVE_PED_SCRIPTED_TASK_EVENT] = true;
	eventProtectionsBool[GIVE_PED_SEQUENCE_TASK_EVENT] = true;
	eventProtectionsBool[NETWORK_START_PED_ARREST_EVENT] = true;
	eventProtectionsBool[NETWORK_START_PED_UNCUFF_EVENT] = true;
	eventProtectionsBool[NETWORK_SOUND_CAR_HORN_EVENT] = true;
	eventProtectionsBool[NETWORK_ENTITY_AREA_STATUS_EVENT] = true;
	eventProtectionsBool[NETWORK_GARAGE_OCCUPIED_STATUS_EVENT] = true;
	eventProtectionsBool[PED_CONVERSATION_LINE_EVENT] = true;
	eventProtectionsBool[SCRIPT_ENTITY_STATE_CHANGE_EVENT] = true;
	eventProtectionsBool[NETWORK_PLAY_SOUND_EVENT] = true;
	eventProtectionsBool[NETWORK_STOP_SOUND_EVENT] = true;
	eventProtectionsBool[NETWORK_BANK_REQUEST_EVENT] = true;
	eventProtectionsBool[REQUEST_DOOR_EVENT] = true;
	eventProtectionsBool[NETWORK_TRAIN_REQUEST_EVENT] = true;
	eventProtectionsBool[NETWORK_TRAIN_REPORT_EVENT] = true;
	eventProtectionsBool[MODIFY_VEHICLE_LOCK_WORD_STATE_DATA] = true;
	eventProtectionsBool[REQUEST_PHONE_EXPLOSION_EVENT] = true;
	eventProtectionsBool[REQUEST_DETACHMENT_EVENT] = true;
	eventProtectionsBool[NETWORK_CRC_HASH_CHECK_EVENT] = true;
	eventProtectionsBool[BLOW_UP_VEHICLE_EVENT] = true;
	eventProtectionsBool[NETWORK_RESPONDED_TO_THREAT_EVENT] = true;
	eventProtectionsBool[NETWORK_SHOUT_TARGET_POSITION] = true;
	eventProtectionsBool[VOICE_DRIVEN_MOUTH_MOVEMENT_FINISHED_EVENT] = true;
	eventProtectionsBool[PICKUP_DESTROYED_EVENT] = true;
	eventProtectionsBool[UPDATE_PLAYER_SCARS_EVENT] = true;
	//eventProtectionsBool[NETWORK_CHECK_EXE_SIZE_EVENT] = true;
	eventProtectionsBool[REMOVE_STICKY_BOMB_EVENT] = true;
	eventProtectionsBool[NETWORK_CHECK_CODE_CRCS_EVENT] = true;
	eventProtectionsBool[INFORM_SILENCED_GUNSHOT_EVENT] = true;
	eventProtectionsBool[PED_PLAY_PAIN_EVENT] = true;
	eventProtectionsBool[CACHE_PLAYER_HEAD_BLEND_DATA_EVENT] = true;
}

bool handleEvent(CNetGamePlayer* sender, CNetGamePlayer* receiver, unsigned int eventID, eventArgumentInfo* eventInfo) {
	//printf("eventInfo: 0x%X\n",(unsigned int)eventInfo);
	//eventArgumentData *eventData = eventInfo->args;
	int senderid = sender->nonPhysicalPlayerData->playerIndex;
	if (ClientBlockEvents[senderid])
	{
		return false;
	}
	if (eventProtectionsBool[eventID]) {
		return eventProtectionsFunctions[eventID].func(sender, receiver, eventInfo->data);//eventInfo->data ain't correct...
	}
	return true;
}

unsigned int eventHandlerData[4];
unsigned int eventHandlerDataPatch[4];
opd_s eventHandler_t = { 0xA033F4,TOC };
void(*eventHandler)(unsigned long long r3, unsigned long long r4, unsigned long long r5, unsigned long long r6, unsigned long long r7, unsigned long long r8, unsigned long long r9, unsigned long long r10) = (void(*)(unsigned long long, unsigned long long, unsigned long long, unsigned long long, unsigned long long, unsigned long long, unsigned long long, unsigned long long)) & eventHandler_t;
unsigned int getAddressFromEventIndex(unsigned int eventID, unsigned int r25) {
	unsigned int val1 = (eventID << 2) + r25 + 0x13AD4;
	//now we are starting at line 0xA03514
	unsigned int opdPTR = *(volatile unsigned int*)val1;
	if (val1 != 0) {
		return *(volatile unsigned int*)opdPTR;//this should always hit
	}
	return 0;//this should never hit
}
__attribute__((noinline)) void eventHandlerDetour(/*unsigned long long zero, */unsigned long long r3, unsigned long long r4, unsigned long long r5, unsigned long long r6, unsigned long long r7, unsigned long long r8, unsigned long long r25Val, unsigned long long eventID) {
	//printf("EventID: 0x%X\nr25: 0x%X\n",eventID,r25Val);
	volatile unsigned int eventAddress = getAddressFromEventIndex(eventID, r25Val);
	//printf("event address: 0x%X\n\n",eventAddress);
	opd_s eventFunc_t = { eventAddress,TOC };
	void(*eventFunc)(ui64 r3, ui64 r4, ui64 r5, ui64 r6, ui64 r7, ui64 r8) = (void(*)(ui64, ui64, ui64, ui64, ui64, ui64)) & eventFunc_t;
	if (eventAddress != 0) {
		eventArgumentInfo* eventInfo = (eventArgumentInfo*)r3;
		CNetGamePlayer* sender = (CNetGamePlayer*)r4;
		CNetGamePlayer* receiver = (CNetGamePlayer*)r5;
		bool shouldCall = handleEvent(sender, receiver, eventID, eventInfo); //you got no notifys
		if (shouldCall) {
			//printf("Calling: 0x%X\n",eventAddress);//eventAddress is correct here...
			eventFunc(r3, r4, r5, r6, r7, r8);//crashes on this
		}
	}
}


__attribute__((naked)) void eventHandlerPatchDetour(unsigned long long r3, unsigned long long r4, unsigned long long r5, unsigned long long r6, unsigned long long r7, unsigned long long r8, unsigned long long r9, unsigned long long r10) {
	//store link register
	__asm("stdu %r1, -0xB0(%r1)");
	__asm("mflr %r0");
	__asm("std %r0, 0xC0(%r1)");

	//actual fucking code
	__asm("mr %r9, %r25");
	__asm("mr %r10, %r28");
	__asm("mr %r3, %r31");
	__asm("bl ._Z18eventHandlerDetouryyyyyyyy");

	//retreive link register
	__asm("ld %r0, 0xC0(%r1)");
	__asm("mtlr %r0");
	__asm("addi %r1, %r1, 0xB0");
	__asm("blr");
}

//#define __stw( a, offset, p ) __extension__ ({ __asm__(  "stw %0, %1( %2 )" : : "r"( a ), "I"( offset ), "b"( p ) : "memory" ); })
void patchEventHandlerToPreserver28() {
	//this function makes it so at 0xA0356C r28 is not changed so r28 will contain the event ID
	*(volatile unsigned int*)0xA03510 = 0x7CC32814;
	*(volatile unsigned int*)0xA03514 = 0x80C60000;
	*(volatile unsigned int*)0xA03518 = 0x2C060000;
	*(volatile unsigned int*)0xA0354C = 0x81260000;
	//unsigned int var = 0;
	//__asm__(  "stw %r28, 0( %0 )" : "b"( var )  );
}

void makeEventHandlerGoToMyDetour() {
	unsigned int Destination = *(volatile unsigned int*)((unsigned int)eventHandlerPatchDetour);//read address from opd struct

	unsigned int lisr11 = (0x3D600000) + ((Destination >> 16) & 0xFFFF);			// lis %r11, dest>>16
	if (Destination & 0x8000)											// if bit 16 is 1...
		lisr11 += 1;
	unsigned int addi = (0x396B0000) + (Destination & 0xFFFF);					// addi %r11, %r11, dest&OxFFFF
	unsigned int mtctrr11 = (0x7D6903A6);											// mtctr %r11

	*(volatile unsigned int*)0xA0354C = lisr11;
	*(volatile unsigned int*)0xA03550 = addi;//this overrites the code that moves r31 into r3 so we gotta fix that at the top of the func later
	*(volatile unsigned int*)0xA03558 = mtctrr11;
}

void eventHandlerDetourStart() {
	initEventProtectionsFunctions();
	patchEventHandlerToPreserver28();
	makeEventHandlerGoToMyDetour();
}

struct N4rage21sysMemSimpleAllocatorE {
	ClassData* classData;
};
struct N4rage12netEventBaseE {
	ClassData* classData;
	int dataA;
	int dataB;
	int C;
	int D;
	int E;
	int F;
	int G;
	int dataH;
	bool isFreeze() {
		return dataH == 3;//0x177 on valid sometimes
	}
};

struct N4rage13netConnection7InFrameE {//r26 in the data below
	ClassData* classData;
	int ink0;
	N4rage21sysMemSimpleAllocatorE* allocater;
	N4rage12netEventBaseE* netEventBase;
};

//0x18ACC05 is the check
#define GAME_AWARD_CHECK_BOOL ((bool*)0x18ACC05)
int GAME_AWARD_CHECK_CONST = 0xCE6039E6;
#define GAME_AWARD_CHECK (*(char*)(0xcfeaf5e3^GAME_AWARD_CHECK_CONST))
bool okayOnThisSCHash(unsigned int hash) {
	if (hash == 0xD36120CE && GAME_AWARD_CHECK == 1) {//game_award
		return false;
	}
	return true;
}

__NO_INLINE bool eventFunction_special(unsigned int r3, unsigned int r4, unsigned int r5, unsigned int eventAddress) {

	bool callit = true;
	if (disable_all_events/* && eventAddress == 0xA15C24*/)
		return false;

	return callit;
}

__NO_INLINE unsigned int eventFunction_special_Hook(unsigned int r3, unsigned int r4, unsigned int r5, unsigned int eventAddress) {
	if (eventFunction_special(r3, r4, r5, eventAddress))
		return call<unsigned int>(eventAddress)(r3, r4, r5);
	return 0;
}

__NAKED unsigned int eventFunction_special_Hook_nakey(unsigned int r3, unsigned int r4, unsigned int r5, unsigned int eventAddress) {
	__asm__("mr %r4, %r27");
	__asm__("mr %r5, %r28");
	//__asm__("b ._Z21eventFunction_specialjjjj");
	__asm__("b ._Z26eventFunction_special_Hookjjjj");
}

__NO_INLINE void eventFunction_special_Hook_setup() {
	PatchInJump2(0xD1412C, (int)eventFunction_special_Hook_nakey, true);//linked is true
}

void unk_0x5ECF955D_hook(unsigned int r3) {

	unsigned int arg = *(volatile unsigned int*)*(volatile int*)(r3 + 0x8);
	unsigned int retVal = call<unsigned int>(0x429E70)(arg);//call the native func
	if (!okayOnThisSCHash(retVal)) {
		retVal = 0;
	}
	unsigned int addr = *(volatile unsigned int*)(r3 + 0x0);
	*(volatile unsigned int*)addr = retVal;
}

void setup_unk_0x5ECF955D_hook() {
	PatchInJumpAddr(0x159D608, (int)unk_0x5ECF955D_hook, false);
}

#define TUTORIALBYPASSSAFE ((bool*)(0x18AD748))
int TUTORIALBYPASS1 = 0x8ce94334;
#define TUTORIALBYPASS ((bool*)(0x8D63947C^TUTORIALBYPASS1))
void triggerScriptEventHook(NativeArg_s* data) {
	//int hash = data->ArgValues[0].i;
	bool* get = (bool*)(data-> ArgValues[1].ui);
	int hash = data->ArgValues[0].i;
	int ret = call<int>(0x42D020)(data->ArgValues[0], data->ArgValues[1], data->ArgValues[2]);
	*(data->ReturnValue) = ret;

	if (hash == 1323319832) {//this is the stat that shows the message up
		//printf("In here!\n");
		*get = 1;
	}
	if (hash == 1323319832 || hash == 1485187367 || hash == 129572558 || hash == 211659663 || hash == -714601723 || hash == -2107844084 || hash == -1816917820 || hash == 1332713212) {
		//printf("In here 2!\n");
		*get = 1;
	}

	//1323319832 needs to be true for the dialog message to show up
	//if (*TUTORIALBYPASS)
	//	*get = 1;
}
void setuptriggerScriptEventHook() {
	//actually STAT_GET_BOOL hook
	PatchInJumpAddr(0x159EEE8, (int)triggerScriptEventHook, false);
}

void CGameScriptHandlerNetComponent__setMemorySyncPlayers_setAreaAsSynced(unsigned int CGameArrayMgr, char* syncAddress, unsigned int syncSizeInBytes, CGameScriptHandlerNetwork* script, char unk1) {
	call<void>(0xA00304)(CGameArrayMgr, syncAddress, syncSizeInBytes, script, unk1);
}

int Read_Global_Address(int a_uiGlobalID)
{
	int Ptr = *(volatile int*)((TunablePointer - 0x04) + (((a_uiGlobalID / 0x40000) & 0x3F) * 4));
	if (Ptr != 0)
		return (Ptr + ((a_uiGlobalID % 0x40000) * 4));
	return 0;
}

//this function is basically trying to replicated
//A5A674 CGameScriptHandlerNetComponent__setMemorySyncPlayers
//or
//3E893C NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES
bool syncAreaOfMem(int globalStart, unsigned int sizeOfGlobals) {
	unsigned int sizeInBytes = sizeOfGlobals * 4;
	char* syncAddress = (char*)Read_Global_Address(globalStart);
	//printf("1\n");
	if (!VALID_ADDR(freemodeScriptCGameScriptHandlerNetwork))
		return false;
	//printf("2\n");
	if (!VALID_ADDR(syncAddress))
		return false;
	//printf("3\n");
	if (!VALID_ADDR(getG_CGameArrayMgr()))
		return false;
	//printf("got this far...\n");
	char unk1 = 0;
	if (VALID_ADDR(freemodeScriptCGameScriptHandlerNetwork->cGameScriptHandlerNetComponent)) {
		//printf("Shits valid, yo 0x%X\n",freemodeScriptCGameScriptHandlerNetwork->cGameScriptHandlerNetComponent);
		unk1 = *(char*)(freemodeScriptCGameScriptHandlerNetwork->cGameScriptHandlerNetComponent + 0xAC);//froze onn this
	}
	//printf("grabbed that\n");
	*(volatile unsigned int*)0x9F83B8 = 0x4E800020;
	*(volatile unsigned int*)0x0130D36C = 0x60000000;
	*(volatile unsigned int*)0x0130D4CC = 0x60000000;
	CGameScriptHandlerNetComponent__setMemorySyncPlayers_setAreaAsSynced(getG_CGameArrayMgr(), syncAddress, sizeInBytes, freemodeScriptCGameScriptHandlerNetwork, unk1);
	//inside here, it hit a trap at:
	//0x0130D36C
	//0x0130D4CC
	//then eventually these ticked:
	//0x009FBA00
	//0x009FBBC8
	//0x009FBBCC
	printf("done!");
	NETWORK::_0xA71A1D2A();
	NETWORK::_0x0B739F53();//this is a bool check, idk just goinng here anyways
	return true;
}

//example would be 0x1CF7374 for pool_NetworkEntityAreas_32CNetworkEntityAreaWorldStateData
bool doesPoolHaveOpenSlot(unsigned int poolPointer) {
	unsigned int poolAddr = *(unsigned int*)poolPointer;
	int neg1check = *(int*)(poolAddr + 0x10);
	if (neg1check == -1) {
		if (*(int*)(poolAddr + 0x1C) == 0)
			return false;
		if (*(int*)(poolAddr + 0x24) == 0)
			return false;
		//probably an issue.... but we'll stick to this
	}
	return true;
}

char SCRIPT_WORLD_STATE_EVENT_local_hook_orig[4 * 4];
char SCRIPT_WORLD_STATE_EVENT_local_hook_patch[4 * 4];
int SCRIPT_WORLD_STATE_EVENT_local_hook(unsigned int r3, unsigned int r4, unsigned int r5) {

	printf("SCRIPT_WORLD_STATE_EVENT_local: 0x%X, 0x%X, 0x%X\n", r3, r4, r5);

	bool canCall = true;
	if (!doesPoolHaveOpenSlot(0x1CF7374)) {
		printf("Error detected trying to call SCRIPT_WORLD_STATE_EVENT_local!\n");
		canCall = false;
	}

	int ret = 0;

	memcpy((void*)0x12CA5B4, SCRIPT_WORLD_STATE_EVENT_local_hook_orig, 4 * 4);
	if (canCall == true)
		ret = call<int>(0x12CA5B4)(r3, r4, r5);
	memcpy((void*)0x12CA5B4, SCRIPT_WORLD_STATE_EVENT_local_hook_patch, 4 * 4);
	return ret;
}

void setup_SCRIPT_WORLD_STATE_EVENT_local() {
	memcpy(SCRIPT_WORLD_STATE_EVENT_local_hook_orig, (void*)0x12CA5B4, 4 * 4);
	PatchInJump2(0x12CA5B4, (int)SCRIPT_WORLD_STATE_EVENT_local_hook, false);
	memcpy(SCRIPT_WORLD_STATE_EVENT_local_hook_patch, (void*)0x12CA5B4, 4 * 4);
}

opd_s NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES_t = { 0x3E893C,TOC };
void (*NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES)(void* g_pointer, unsigned int size) = (void(*)(void*, unsigned int)) & NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES_t;

void setGlobalAsOtherPlayers(int globalNumber, int sizeOfGlobal) {
	//sizeOfGlobal * 0x4 has to be evenly divisible by 0x12 for it to work properly
	unsigned int addr = Read_Global_Address(globalNumber);
	if (addr != 0) {
		NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES((void*)addr, sizeOfGlobal);
		//printf("Set 0x%X size 0x%X*4 to be global for players\n",addr,sizeOfGlobal);
	}
}

bool didit = true;
void registerPlayerBroadcastVariablesHookFunc() {
	if (didit) {
		//set trap so we can see the argument
		//*(unsigned int*)0xA00428 = TRAP;
		//this line will trigger the freeze
		NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES((void*)Read_Global_Address(262145 + 4715), 1);//doing this and messing up the order works

		didit = false;
		//printf("injected\n");
	}
}

void registerPlayerBroadcastVariablesHook(unsigned int data) {
	unsigned int args = *(volatile unsigned int*)(data + 0x8);
	unsigned int arg1 = *(volatile unsigned int*)args;
	unsigned int arg2 = *(volatile unsigned int*)(args + 0x4);
	//printf("broadcast vars: 0x%X, 0x%X %s\n",arg1,arg2,SCRIPT::GET_THIS_SCRIPT_NAME());
	NETWORK_REGISTER_PLAYER_BROADCAST_VARIABLES((void*)arg1, arg2);
	//NETWORK::NETWORK_REGISTER_HOST_BROADCAST_VARIABLES(arg1,arg2);
	//printf("Called orig setter\n");
	registerPlayerBroadcastVariablesHookFunc();
}
void setupRegisterPlayerBroadcastVariablesHook() {
	//printf("setup player vars hook\n");
	PatchInJumpAddr(0x15891D0, (int)registerPlayerBroadcastVariablesHook, false);
	//important fix
	*(volatile unsigned int*)0x9FBA00 = 0x60000000;
	*(volatile unsigned int*)0x9FBBC8 = 0x60000000;
	*(volatile unsigned int*)0x9FBBCC = 0x60000000;
	//spam freeze fix (jk these 2 also did it):
	//*(volatile unsigned int*)0x0130D36C = 0x60000000;
	//*(volatile unsigned int*)0x0130D4CC = 0x60000000;
	/**(volatile unsigned int*)0x0130D0F4 = 0x60000000;*/
}

namespace TYPES {
	enum vehicleType {
		AUTOMOBILE,
		BIKE,
		BOAT,
		DOOR,
		HELI,
		OBJECT,
		PED,
		PICKUP,
		PICKUP_PLACEMENT,
		PLANE,
		SUBMARINE,
		PLAYER,
		TRAILER,
		TRAIN,
		GLASS_PANE
	};
};

//So these RPFTYPES are like weird because I don't quite understand why they are different than TYPES but they are, so not all are correct
namespace RPFTYPES {
	enum vehicleType {
		AUTOMOBILE,
		PLANE,//correct
		BOAT,
		DOOR,
		PED,
		OBJECT,
		HELI,//correct
		PICKUP,
		PICKUP_PLACEMENT,
		BIKE,
		SUBMARINE,
		PLAYER,
		TRAILER,
		TRAIN,
		GLASS_PANE
	};
};
unsigned int modelHashToAddress(unsigned int hash) {
	//returns CVehicleModelInfo
	opd_s modelHashToAddress_t = { 0x9D9830,TOC };//appears to be the same
	unsigned int (*modelHashToAddress_1)(unsigned int hash, unsigned int* unk1) = (unsigned int(*)(unsigned int, unsigned int*)) & modelHashToAddress_t;
	unsigned int store = 0xFFFF;
	return modelHashToAddress_1(hash,/*0x10070200*/&store);
}

//same as above
unsigned int getCVehicleModelInfo(unsigned int hash) {
	opd_s modelHashToAddress_t = { 0x9D9830,TOC };
	unsigned int (*modelHashToAddress_1)(unsigned int hash, unsigned int* store) = (unsigned int(*)(unsigned int, unsigned int*)) & modelHashToAddress_t;
	unsigned int a;
	return modelHashToAddress_1(hash, &a);
}

CObjModelInfo* getCModelInfo(unsigned int hash) {
	return (CObjModelInfo*)modelHashToAddress(hash);
}
char* getPlayerRealNameFromIndex(int player) {
	CNetGamePlayer* p = getCNetGamePlayer(player);
	if (VALID_ADDR(p)) {
		CPlayerInfo* info = p->playerInfo;
		if (VALID_ADDR(info)) {
			return info->name;
		}
	}
	return 0;
}

int playerTryingToFreezeYou = -1;
bool PedFreezeDetected;
bool dontDoObjectAntiFreeze = false;
#define shouldSpawnPeds ((bool*)0x193ECB0)
unsigned int shouldSpawnPedsp1 = 0x6A18A9D7;
#define shouldSpawnPedsP2 *(char*)(0x6B8B4567^shouldSpawnPedsp1)

#define changeModelPlayerId_ptr ((char*)0x1933F34)
unsigned int changeModelPlayerId_key = 0x6B8B4567;
#define changeModelPlayerId_safe *(char*)(0x6A187A53^changeModelPlayerId_key)

#define changeModelBoolValue_ptr ((bool*)0x188AECC)
unsigned int changeModelBoolValue_key = 0x4BCF72;
#define changeModelBoolValue_safe *(bool*)(0x1C361BE^changeModelBoolValue_key)
bool isFreezePed(unsigned int hash) {

	/*
	0x3F039CBA
0x856CFB02
0x2D7030F3
ig_lamardavis  0x65B93076
ig_orleans 0x61D4C771
a_c_mtlion 0x1250D7BA
//ig_lamardavis 0x65B93076
	*/
	switch (hash) {
	case 0x3F039CBA://slod_human used in power for v4
	case 0x856CFB02://slod_large_quadped used in power for v8
	case 0x2D7030F3://slod_small_quadped used in power for v9
	case 0x40FD29FF://not sure if this freezes but similar to ones above
	case 0xE0CBBA54://not sure if this freezes but similar to ones above
	case 0x65B93076:
	case 0x61D4C771:
	case 0x1250D7BA:
		//case 0x64611296://alien. temporary for test
		//case 0x65B93076:
		return true;
	};
	return false;
}
void CNetObjPlayer__updateCPlayerAppearanceDataNode_fix(CNetObj* r3, ui64 r4) {
	unsigned int requestedPedHash = *(volatile unsigned int*)(r4 + 0x254);
	int owner = r3->getCurrentOwner();
	//printf("Player (%i) changed model to 0x%X\n",owner,requestedPedHash);
	if (requestedPedHash != 0x705E61F2 && requestedPedHash != 0x9C9EFFD8) {
		changeModelPlayerId_safe = owner;
		if (changeModelBoolValue_safe == true)
			*(volatile unsigned int*)(r4 + 0x254) = 0x705E61F2;//mp_m_freemode_01
		//}
	}
	if (isFreezePed(requestedPedHash)) {
		*(volatile unsigned int*)(r4 + 0x254) = 0x705E61F2;//mp_m_freemode_01
		playerTryingToFreezeYou = owner;
		PedFreezeDetected = true;
	}
	call<int>(0x13CA768)(r3, r4); //0x132B620
}
void CNetObjPlayer__updateCPlayerAppearanceDataNode_fix_1(ui64 r3, ui64 r4) {
	CNetObjPlayer__updateCPlayerAppearanceDataNode_fix((CNetObj*)(r3 - 0x334), r4);
}

void setupAntiPedFreezeHook() {

	//gotta do the 2 functions for the fix
	//first one (not actually used much)
	*(volatile unsigned int*)(0x1C72E70) = *(volatile unsigned int*)((int)CNetObjPlayer__updateCPlayerAppearanceDataNode_fix);
	*(volatile unsigned int*)(0x1C72E70) = *(volatile unsigned int*)((int)CNetObjPlayer__updateCPlayerAppearanceDataNode_fix);
	//second one (used more, does 1 small calculation
	*(volatile unsigned int*)(0x1C72E78) = *(volatile unsigned int*)((int)CNetObjPlayer__updateCPlayerAppearanceDataNode_fix_1);
	*(volatile unsigned int*)(0x1C72E78) = *(volatile unsigned int*)((int)CNetObjPlayer__updateCPlayerAppearanceDataNode_fix_1);
}
bool freezeVehicleDetected;

#define ENTITY_BLOCKER_BOOL ((bool*)0x18ACBAD)
int ENTITY_BLOCKER_CONST = 0x94030503;
#define ENTITY_BLOCKER (*(char*)(0x9589CEAE^ENTITY_BLOCKER_CONST))
#define MAX_PLAYERS 18
#define MAX_VEHICLES_PER_PLAYER 5

// Global/static arrays
static int PlayerVehicleCount[MAX_PLAYERS] = { 0 };
static bool ClientBlockVehicleSpawn[MAX_PLAYERS] = { false };
static bool ClientHasSeenSpawnBlockNotify[MAX_PLAYERS] = { false };
void CNetworkObjectMgr_HandleCloneCreate(ui64 r3, CNetGamePlayer* sender, CNetGamePlayer* receiver, unsigned int entitySpawnType, ui64 r7, ui64 r8, ui64 r9, ui64 r10) {
	//encryptFunctionStart((void*)freezeFixDetour);
	bool callSpawn = true;
	if (ENTITY_BLOCKER == true)
		callSpawn = false;
	if (VALID_ADDR(r9) && VALID_ADDR(sender)) {


		bool doAntiFreezeBool = false;
		//printf("Entity Spawn: %s, entity type (requested): 0x%X, model hash: 0x%X\n"/*, entity type (actual): 0x%X\n"*/,sender->playerInfo->name,entitySpawnType,*(volatile unsigned int*)(r9+0x20)/*,getCModelInfo(*(volatile unsigned int*)(r9+0x20))->modelType*/);
		unsigned int modelHash = *(volatile unsigned int*)(r9 + 0x20);

		if (modelHash == 0x705E61F2 || modelHash == 0x9C9EFFD8) {
			//for spawning ped on join
			callSpawn = true;//cuz entity blocker may block these
		}
		CObjModelInfo* info = getCModelInfo(modelHash);
		if (entitySpawnType > 0xD)
		{
			callSpawn = false;
			doAntiFreezeBool = true;
		}
		if (r7 > 0x10000)
		{
			callSpawn = false;
			doAntiFreezeBool = true;
		}

		/*if (VALID_ADDR(info)) {
			if (entitySpawnType == TYPES::AUTOMOBILE) {
				if (ClientBlockVehicleSpawn[sender->nonPhysicalPlayerData->playerIndex]) {
					callSpawn = false;
				}

				if (PlayerVehicleCount[sender->nonPhysicalPlayerData->playerIndex] >= MAX_VEHICLES_PER_PLAYER) {
					ClientBlockVehicleSpawn[sender->nonPhysicalPlayerData->playerIndex] = true;
					if (!ClientHasSeenSpawnBlockNotify[sender->nonPhysicalPlayerData->playerIndex])
					{
						ClientHasSeenSpawnBlockNotify[sender->nonPhysicalPlayerData->playerIndex] = true;

						char* name = "UNK";
						if (VALID_ADDR(sender->playerInfo))
							name = sender->playerInfo->name;

						char buf[100];
						snprintf(buf, sizeof(buf), "%s is now ~y~blocked~w~ from spawning vehicles (Limit Reached)", name);
						print2(buf);
					}

					callSpawn = false;
				}

				PlayerVehicleCount[sender->nonPhysicalPlayerData->playerIndex]++;
			}
		}*/
		if (entitySpawnType == TYPES::OBJECT) {//0x5
			uint64_t longHash = *(uint64_t*)(r9 + 0x20) >> 27;//the whole struct when spawning a vehicle as an object is off put by 5 bits for some fucking reason
			//so what I do is grab the next 2 ints, and then shift it over 27 bits, then convert to an integer.
			unsigned int r = (unsigned int)(longHash & 0xFFFFFFFF);

			//printf("Detected real hash: 0x%X\n",r);

			bool isModelAVehicle = call<int>(0x4364EC)(r);//this is safe
			//0xCEEA3F4B shows up as 0x267751FA
			if (isModelAVehicle) {
				//this happens when they spawn a vehicle as an object, which would cause freeze such as barrarcks
				//printf("Caught the freeze\n");
				doAntiFreezeBool = true;
			}
		}
		/*if (isFreezePed(modelHash)) {
			char *name = "UNK";
			if (VALID_ADDR(sender->playerInfo))
				name = sender->playerInfo->name;
			snprintf(freezeVehicleDetectedText,sizeof(freezeVehicleDetectedText),"~b~%s ~r~is trying to freeze you with a ped!\n",name);//tried to freeze you
			printf(freezeVehicleDetectedText);
			playerTryingToFreezeYou = -1;
			if (VALID_ADDR(sender->nonPhysicalPlayerData))
				playerTryingToFreezeYou = sender->nonPhysicalPlayerData->playerIndex;
			freezeVehicleDetected = true;
			callSpawn = false;
		}*/
		//printf("Model spawn requested: 0x%X %i\n",modelHash);

		if (VALID_ADDR(info)) {
			if (entitySpawnType == TYPES::PLANE) {
				unsigned int cmpType = RPFTYPES::PLANE;//in rpf, 1 is plane
				if (info->modelType != cmpType) {
					doAntiFreezeBool = true;
				}
			}
			if (entitySpawnType == TYPES::BIKE) {
				unsigned int cmpType = RPFTYPES::BIKE;//in rpf, 1 is plane
				if (info->modelType != cmpType) {
					doAntiFreezeBool = true;
				}
			}
			if (entitySpawnType == TYPES::HELI) {
				unsigned int cmpType = RPFTYPES::HELI;
				if (info->modelType != cmpType) {
					doAntiFreezeBool = true;
				}
			}
			if (entitySpawnType == TYPES::SUBMARINE)
			{
				if (modelHash != 771711535)
				{
					drawNotification("Invaild Submarine Model Spawned");
					doAntiFreezeBool = true;
				}
			}
			if (entitySpawnType == TYPES::PLAYER)
			{
				if (modelHash == -2056455422 || modelHash == 1057201338 || modelHash == 762327283)
				{
					drawNotification("Invaild Player Model Spawned");
					doAntiFreezeBool = true;
				}
			}
			if (entitySpawnType == TYPES::PICKUP)
			{
				callSpawn = false;
			}
			if (entitySpawnType == TYPES::PICKUP_PLACEMENT)
			{
				callSpawn = false;
			}
			if (entitySpawnType == TYPES::TRAILER)
			{
				callSpawn = false;
			}
			if (entitySpawnType == TYPES::TRAIN)
			{
				callSpawn = false;
			}
		}
		if (dontDoObjectAntiFreeze) {
			doAntiFreezeBool = false;
			callSpawn = true;
		}
		if (doAntiFreezeBool) {
			playerTryingToFreezeYou = -1;
			if (VALID_ADDR(sender->nonPhysicalPlayerData)) {
				playerTryingToFreezeYou = sender->nonPhysicalPlayerData->playerIndex;
			}

			freezeVehicleDetected = true;
			callSpawn = false;
		}
	}

	if (callSpawn)
		call<int>(0x133C430)(r3, sender, receiver, entitySpawnType, r7, r8, r9, r10);
}

void setupFreezeFix() {
	*(volatile unsigned int*)(0x1C707E0 + 0x0) = *(volatile unsigned int*)((int)CNetworkObjectMgr_HandleCloneCreate + 0x0);
	*(volatile unsigned int*)(0x1C707E0 + 0x4) = *(volatile unsigned int*)((int)CNetworkObjectMgr_HandleCloneCreate + 0x4);
	setupAntiPedFreezeHook();
}

unsigned int sub_9B3EF8_detour(unsigned int r3) {
	//this is just a direct reverse of the function
	if (r3 == 0)
		return 0;
	call<int>(0x9B3C80)(r3);
	return call<unsigned int>(0x10230)(r3);
}

int scriptCountFreezeHook(unsigned int r3) {
	int value = 0;

	//printf("Called: 0x%X\n",r3);

	if (VALID_ADDR(r3)) {
		value = *(int*)(r3 + 0x3C);
	}
	else {
		//static char outputBuffer[100];
		//snprintf(outputBuffer,sizeof(outputBuffer),"BUG CATCH:\nReport to gopro_2027: 0x%X 0x%X A\n",rpdownloadcompleted,customWaterRead);
		//dialog(outputBuffer);
		//printf(outputBuffer);
	}

	return value;
}

ui64 freezeOtherPartHookFix(ui64 r3, ui64 r4) {
	ui64 ret = 0;
	int checkValue = call<int>(0x150CC84)(r3, r4);
	//printf("Call: 0x%X 0x%X\n",(int)r3,checkValue);
	if (*(int*)(checkValue) == 0) {
		//static char outputBuffer[100];
		//snprintf(outputBuffer,sizeof(outputBuffer),"BUG CATCH:\nReport to gopro_2027: 0x%X 0x%X B\n",rpdownloadcompleted,customWaterRead);
		//dialog(outputBuffer);
		//printf(outputBuffer);
	}
	else {
		ret = call<ui64>(0x48DCD0)(r3, r4);
	}
	return ret;
}

void setupScriptCountFreezeHook() {
	*(ui64*)(0x1C2F820) = *(ui64*)((int)freezeOtherPartHookFix);//fixes the other part, which is where it freezes after v1, it tried to decrement the value in the script that iit can't read

	*(ui64*)(0x1C4E098) = *(ui64*)((int)sub_9B3EF8_detour);//frees up 0x9B3EF8 through 0x9B3F28

	//decrement all the calls of the function by 4
	*(int*)(0x42815C) -= 0x4;
	*(int*)(0x480E94) -= 0x4;
	*(int*)(0x480F18) -= 0x4;

	//patch the byte right before it, because we are moving the function above to make room
	PatchInJump2(0x9B3F2C - 0x4, (int)scriptCountFreezeHook, false);
}
bool inFreemodeScriptFirstPass = false;
ui64 runGtaThread_hook(GtaThread* thread, ui64 r4) {
	ui64 ret = call<ui64>(0x46D604)(thread, r4);
	//printf("Thread Hash: 0x%X %s\n",thread->nameHash, thread->threadName);
	if (thread->nameHash == 0xC875557D) {
		inFreemodeScriptFirstPass = true;
		//printf("Here!\n");
	}
	return ret;
}

void logEventData(int eventID) {
	unsigned int cEventNetwork = call<unsigned int>(0x4283EC)(1, eventID, "GET_EVENT_AT_INDEX");
	if (cEventNetwork != 0) {
		int cEventNetworkId = call<int>(*(int*)*(int*)((*(int*)cEventNetwork) + 0x10))();
		char* eventClassName = (char*)*(int*)((*(int*)((*(int*)cEventNetwork) - 0x4)) + 0x4);
		if (cEventNetworkId != 0xA6)//normal script event... too many of them
			printf("Received event: 0x%X 0x%X %s\n", cEventNetworkId, *(int*)cEventNetwork, eventClassName);
	}
}

bool ClientBlockSync[18];
bool ClientBlockSyncInt[18];
uint32_t CNetworkObjectMgr_HandleCloneSync(uint32_t cNetworkObjectMgr, uint32_t CNetGamePlayer_client, uint32_t CNetGamePlayer_self, uint32_t syncTreetype, uint32_t syncTreeid, uint32_t buffer, uint32_t unknown, uint32_t timestamp)
{
	uint32_t sync_pool = call<uint32_t>(0x13398D4)(cNetworkObjectMgr, syncTreetype); //0x13398D4
	uint32_t playerInfo = *(volatile uint32_t*)(CNetGamePlayer_client + 0x78);
	char* name = 0;
	if (VALID_ADDR(playerInfo)) {
		name = (char*)(playerInfo + 0x10);
	}
	else {
		name = "Someone";
	}
	uint8_t player = *(volatile uint8_t*)(CNetGamePlayer_client + 0x29);
	static char buf[100];
	//printf("Player: %s, synctreetype: %i, synctreeid: %i, buffer: %i, syncpool: %i\n", name, syncTreetype, syncTreeid, buffer, sync_pool);
	if (ClientBlockSyncInt[player])
		return 1;
	if (sync_pool == 0)
	{
		//Thx gopro to detect:
		if (CNetGamePlayer_client)
		{
			if (!ClientBlockSyncInt[player])
			{
				static char buf[100];
				//sprintf(buf, "Freeze (Sync pool) attempted by: ~r~%s", name);
				sprintf(buf, "%s tried to ~r~freeze~w~ you Sync pool", name);
				print2(buf, 2000);
				//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", player);
				//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", player);
				//PlayerMods::notify("~g~Lexicon Protection\n~y~www.lexicongta.com", player);
				//PlayerMods::notify("Extortion Protection\n~y~www.extortiondev.com", player);
				ClientBlockSyncInt[player] = true;
				return 1;
			}
			return 1;
		}
		return 1;
	}
	if (syncTreetype < 0 || syncTreetype > 13) //is weird bc on 3ta the normal syncs types are 14 or 15 i think
	{
		if (!ClientBlockSyncInt[player])
		{
			//sprintf(buf, "Freeze (Sync out bounds) attempted by: ~r~%s", name);
			sprintf(buf, "%s tried to ~r~freeze~w~ you Invalid SyncTree", name);
			print2(buf, 2000);
			//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", player);
			//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", player);
			//PlayerMods::notify("~g~Lexicon Protection\n~y~www.lexicongta.com", player);
			//PlayerMods::notify("Extortion Protection\n~y~www.extortiondev.com", player);
			ClientBlockSyncInt[player] = true;
			return 1;
		}
		return 1;
	}
	int16_t netObjectMgrBase__GetNetworkObject = call<int16_t>(0x9F8C38)(cNetworkObjectMgr, syncTreeid, true);
	if (netObjectMgrBase__GetNetworkObject && syncTreetype != (int16_t)syncTreetype)
	{
		if (!ClientBlockSyncInt[player])
		{
			sprintf(buf, "%s tried to ~r~freeze~w~ you Invalid Net Object", name);
			print2(buf, 2000);
			//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", player);
			//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", player);
			//PlayerMods::notify("Extortion Protection\n~y~www.extortiondev.com", player);
			ClientBlockSyncInt[player] = true;
			return 1;
		}
		return 1;
	}
	if (syncTreeid == 0)
	{
		if (!ClientBlockSyncInt[player])
		{
			//SemjasesBunker = true;
			//sprintf(buf, "Freeze (Sync out bounds) attempted by: ~r~%s", name);
			sprintf(buf, "%s tried to ~r~freeze~w~ you Invalid SyncTree", name);
			print2(buf, 2000);
			//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", player);
			//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", player);
			//PlayerMods::notify("~g~Lexicon Protection\n~y~www.lexicongta.com", player);
			//PlayerMods::notify("Extortion Protection\n~y~www.extortiondev.com", player);
			ClientBlockSyncInt[player] = true;
			return 1;
		}
		return 1;
	}

	if (timestamp == 0)
	{
		if (!ClientBlockSyncInt[player])
		{
			//sprintf(buf, "Freeze (Sync out bounds) attempted by: ~r~%s", name);
			sprintf(buf, "%s tried to ~r~freeze~w~ you Invalid SyncTree", name);
			print2(buf, 2000);
			//PlayerMods::notify("~b~Paradise Anti-Freeze\n~r~paradisesprx.net", player);
			//PlayerMods::notify("~r~Protected By ~g~LTS ~b~SPRX", player);
			//PlayerMods::notify("~g~Lexicon Protectio\n~y~www.lexicongta.com", player); n/
			//PlayerMods::notify("Extortion Protection\n~y~www.extortiondev.com", player);
			ClientBlockSyncInt[player] = true;
			return 1;
		}
		return 1;
	}

	/*std::uint8_t plyr = *(volatile uint8_t*)(CNetGamePlayer_client + 0x29);

	if (plyr && blocksyncs[plyr])
	{
		return 1;
	}*/

	return call<int>(0x133D6EC)(cNetworkObjectMgr, CNetGamePlayer_client, CNetGamePlayer_self, syncTreetype, syncTreeid, buffer, unknown, timestamp); //0x12B0ECC
}

void setupSub133D6EC() {
	*(uint64_t*)0x1C707F0 = *(uint64_t*)CNetworkObjectMgr_HandleCloneSync;
}

char* getPlayerRealName(int player) {
	/*__asm("lis %r3, 0xFFEE");//3C 60 FF EE
	__asm("ori %r3, %r3, 0xDDCC");//60 63 DD CC
	__asm("blr");//4E 80 00 20
	//total: 3C 60 FF EE 60 63 DD CC 4E 80 00 20
	//(byte)0x3C(byte)0x60(byte)0xFF(byte)0xEE(byte)0x60(byte)0x63(byte)0xDD(byte)0xCC(byte)0x4E(byte)0x80(byte)0x00(byte)0x20

	*/

	CNetGamePlayer* netgameplayer = getCNetGamePlayer(player);
	if (VALID_ADDR(netgameplayer)) {
		return netgameplayer->playerInfo->name;
	}
	return 0;
}

bool isPlayerValid(char* name) {
	bool isInvalid = GAMEPLAY::ARE_STRINGS_EQUAL(name, "**Invalid**") && strstr("**Invalid**", name);
	if (!isInvalid) {
		return true;
	}
	else {
		return false;
	}
}


#define IS_LOADED_INTO_LOBBY ((bool)(*(int*)(*(int*)0x1CF72C4+0xA098) == 8)) 
void networkEventHandlerForStuffLikeKick__hook(unsigned int r3, unsigned int r4, unsigned int r5) {
	//encryptFunctionStart_quick(networkEventHandlerForStuffLikeKick__hook, 1000);
	bool callit = true;


	int evtid = -1;

	int fiveVal = call<int>(*(int*)(*(int*)(*(int*)r5 + 0xC) + 0x0))(r5);

	//printf("Value we got: %i\n",fiveVal);

	if (fiveVal == 5) {

		unsigned int r26 = *(unsigned int*)(r5 + 0x28);//r26 is N4rage13netConnection7InFrameE which is also r5 sooo idk
		int val = call<int>(0x16276C4)(&evtid, *(unsigned int*)(r26 + 0x48), *(unsigned int*)(r26 + 0x44));

		if (val != 0) {
			int someWeirdID = 0;//*(int*)(r26 + 0x4 * 13);//0xE0 or 0x67 normally on job invite, but it is 0 for the freeze
			N4rage13netConnection7InFrameE* connFrame = (N4rage13netConnection7InFrameE*)r26;

			char* freezeval_ptr = (char*)(*(int*)(r26 + 0x48));
			//int val1 = *(int*)(ptr + 0x0);
			//int val2 = *(int*)(ptr + 0x4);

			char freezeval_arr[] = { 0xC9, 0x18, 0x35, 0x90, 0xEA, 0xAA, 0xFA };

			if (evtid != 3 && evtid != 0x20 && evtid != 0x3E && evtid != 0x37 && evtid != 0x3D) {//this is a bug but actually keep this for confusion
				printf("[DEBUG] Event 0x%X\n", evtid);
				// && connFrame->netEventBase->isFreeze()
				//                         0xC9183590            0xEAAAFA02
				//bool freezeVal = val1 == 0xC9183590 && val2 == 0xEAAAFA00;


				//if (freezeVal)printf("Detected the freeze with the freeze values\n");

				//if (evtid != 0x1A && evtid != 0x666) {//sig for freeze, got other values for the other methods

				if (evtid == 0x1A) {//sig for freeze, this is important since the retards only use 0x1A here but the other ones need to be blocked for the modded freeze
					//if (evtid == 0x1A) {//sig for freeze, got other values for the other methods //old
						/*printf("Got event 1A\n");
						printf("r26: 0x%X\n",r26);
						printf("r3, r4, r5, r26, val: 0x%X 0x%X 0x%X 0x%X 0x%X\n", *(unsigned int*)0x1CF72C4, r4, r5, r26, val);
						__asm("trap");
						print2("Anti freeze!");*/

					bool freezeVal = true;
					for (int i = 0; i < sizeof(freezeval_arr); i++) {
						if (freezeval_ptr[i] != freezeval_arr[i])
							freezeVal = false;//they are not equal, so no freeze detected
					}

					if (freezeVal) {//tge sigs match for the broken freeze
						int shid = NETWORK::NETWORK_GET_HOST_OF_SCRIPT("freemode", -1, 0);
						char* name = PLAYER::GET_PLAYER_NAME(shid);
						char* myname = getPlayerRealName(PLAYER::PLAYER_ID());
						if (name != myname) {//check so no invaild name is used
							if (!isPlayerValid(name))
								name = "Someone";
							char buf[300];
							snprintf(buf, sizeof(buf), "%s tried to ~r~freeze~w~ you using ~y~invaild transition params~w~\n", name);
							print2(buf, 4000);
						}
						callit = false;//actually... need some sort of check and idk what values to check lol
					}
				}
				/*if (evtid == 0x666)
				{
					callit = false;
				}*/
				/*if (evtid == 0x777)
				{
					callit = false;
				}*/

				/*if (evtid == 0x666)
				{
					fan80 = true;
				}*/

				//if (evtid == 0x64706C78) //freeze paradise rizzex
				//{
				//	*(int*)0 = 0;
				//}
				if (evtid == 0xD/**(int*)0x2259578*/) {
					//MsgKickPlayer

					if (!IS_LOADED_INTO_LOBBY) {//only do it if you are in the lobby, otherwise you were kicked while in a transition
						//char buf[300];
						//snprintf(buf, sizeof(buf), "You were kicked by the host while in transition %s %s\n", getHostRealFrFr(), getIp(0, getHostRealFrFr()));
						//print2(buf, 60000);
					}
					else {

						//char buf[300];
						///snprintf(buf, sizeof(buf), "You were kicked by the host %s %s\n", getHostRealFrFr(), getIp(0, getHostRealFrFr()));
						//print2(buf, 60000);

						callit = false;
					}
				}
				if (evtid == 0x9/**(int*)0x2259558*/) {
					//MsgBlacklist

					//printf("You were blacklisted by the host!");

					callit = false;
				}
			}
		}
	}
	/*if (disableAllScriptEvents)
	{
		callit = false;
	}*/

	if (callit)
		call<unsigned int>(0x138E0C8)(*(unsigned int*)0x1CF72C4, r4, r5);
	//else
	//	printf("NOT CALLED\n");
	//encryptFunctionEnd_quick();
}

void setup_networkEventHandlerForStuffLikeKick__hook() {
	//printf("Setting up hook!\n");
	PatchInJump(0x138F9DC, (int)networkEventHandlerForStuffLikeKick__hook);
}
bool doSpoofNameForJoinFix = false;
char doSpoofNameForJoinFixName[20];

//newStruct has to be size of 0x30
void network_handle_to_useable_data(void* handle, void* newStruct) {
	call<int>(0xD247A8)(newStruct);
	call<int>(0x47E2D4)(newStruct, handle, 0xD, "");
	//printf("Made data WPOOOOOOOOOOOOOO\n");
}

//#ifdef oldjoinfixomg
void joinsessionacceptfix_hook(int checkVal, unsigned int r4, unsigned int r3) {
	if (checkVal == 0)
		return;

	//bool doSpoofNameForJoinFix = false;
	//char doSpoofNameForJoinFixName[20];

	//char* evtName = (char*)(r3 + 0x8);
	//char origName[20];
	//strncpy(origName,evtName,20);

	unsigned int spoofedNetworkHandleVal = r3;

	char weirdThingy[0x30];

	if (doSpoofNameForJoinFix) {
		//strncpy(evtName, doSpoofNameForJoinFixName, 20);
		int newMemberHandle[13];
		NETWORK::NETWORK_HANDLE_FROM_USER_ID(doSpoofNameForJoinFixName, newMemberHandle, 13);
		network_handle_to_useable_data(newMemberHandle, weirdThingy);
		spoofedNetworkHandleVal = (unsigned int)weirdThingy;

		//doSpoofNameForJoinFix = false;//will get reset 10 seconds after
	}

	call<int>(0xD23384)(spoofedNetworkHandleVal, r4, 0x34, 0);//storeEventDataIntoCEventNetwork
}
//#endif

void NETWORK_SESSION_WAS_INVITED_hook(unsigned int r3) {
	if (doSpoofNameForJoinFix) {

		*(int*)*(int*)r3 = false;//say I wasn't invited so it doesn't check if they are still there
	}
	else {
		call<int>(0x15874C0)(r3);
	}
}

__NO_INLINE void joinsessionacceptfix() {
	//#ifdef fuckkkyyyyynotgonnamesswiththisbigcodeanymore

		//Patch the 'CEventNetworkInviteAccepted' function
		//encryptFunctionStart((void*)joinsessionacceptfix);
	*(int*)0x1739A4C = 0x30980010;//addic     r4, r24, 0x10
	*(int*)0x1739A50 = 0x7F25CB78;//mr        r5, r25
	PatchInJump2(0x1739A54, (int)joinsessionacceptfix_hook, true);//make it linked
	//encryptFunctionEnd();

	//Patch the 'CEventNetworkInviteConfirmed' function
	//0x1739974
	*(int*)0x1739974 = 0x30980010;//addic     r4, r24, 0x10
	*(int*)0x1739978 = 0x7F25CB78;//mr        r5, r25
	PatchInJump2(0x173997C, (int)joinsessionacceptfix_hook, true);//make it linked

	//#endif

		//*(uint64_t*)(0x1C293D8) = *(uint64_t*)((int)NETWORK_IS_GAMER_IN_MY_SESSION_hook);//make it think they are not already in our session, this is alternative for code above, not sure which one is better

		//*(uint64_t*)(0x1C28CE0) = *(uint64_t*)((int)NETWORK_SESSION_GET_INVITER_hook);//I'm not sure this fixes the issue...
		//*(uint64_t*)(0x1C28B18) = *(uint64_t*)((int)NETWORK_BAIL_hook);//this would patch any bails such as private lobbies, but also possibly cause infinite loading
	*(uint64_t*)(0x1C28CD8) = *(uint64_t*)((int)NETWORK_SESSION_WAS_INVITED_hook);//make it think I wasn't invited so it doesn't check if they are in the lobby
}