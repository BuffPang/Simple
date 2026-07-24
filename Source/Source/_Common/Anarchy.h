#pragma once

#ifdef __Anarchy
#include <vector>
#include <string>
#include <functional>
#ifdef __DBSERVER
#include "../_database/dbmanager.h"
#endif

enum AnarchyDefine : unsigned long
{
	Haste = 1, EnchantedStrength, BountifulTreasure, BoostOfTheMentor, HandOfMidas, TimeWarp, DivineLoot, GiftedExtractor, PowerfulBond
};


struct AnarchySkillBonus
{
	unsigned short dst;
	long adj;
};

struct AnarchySkillParameter
{
	long long cost;
	unsigned long skillId;
	long timeLasting;
	AnarchySkillBonus bonus[2];
	std::string icon;
	std::string name;
	std::string description;
	bool stackable;

	bool isStackable() const { return stackable; }
	bool isEmpty() const { return skillId == NULL_ID; }
	explicit AnarchySkillParameter(): cost(0), skillId(NULL_ID), timeLasting(0), stackable(false)
	{
	}
};

struct AnarchySkillOn 
{
	unsigned long skillId;
	long long tickEnd;
};

class Anarchy
{
public:
	std::vector<AnarchySkillParameter> anarchyList;
	std::vector<AnarchySkillOn> runningSkills;
	bool findRunningSkill(const unsigned long skillId) const;

	const AnarchySkillParameter& findSkillInfo(const unsigned long skill);
	void serializeRunningSkills(CAr &ar);
	void iterator(std::function<void(const std::vector<AnarchySkillParameter>::const_iterator it)> && func);
	size_t listSize() const;

#ifndef __DBSERVER
	void processAnarchy();
#endif
#ifdef __DBSERVER
	AnarchySkillOn& lastAddedSkill();
#endif
};

#ifdef __DBSERVER
#include "../DatabaseServer/dbcontroller.h"
#include "dptrans.h"
extern AppInfo g_appInfo;

class AnarchyDBController : public CDbController
{
	void OnTimer() override;
	bool addSkill(const unsigned long skillId);
	void Handler(const LPDB_OVERLAPPED_PLUS pov, const DWORD dwCompletionKey) override;
public:
	enum { eInit, eAnarchySkillUse };
	void restoreRunningSkills();
	bool postMessage(int nQuery, BYTE* lpBuf = nullptr, int nBufSize = 0, DWORD dwCompletionKey = 0U);
};
#endif

class AnarchyManage
{
	static Anarchy ana;
#ifdef __DBSERVER
	static AnarchyDBController controller;
#endif

public:
	static Anarchy& getAnarchy() { return ana; }
#ifdef __DBSERVER
	static AnarchyDBController& getDb() { return controller; }
	static void initDb();
#endif
	static bool loadAnarchySkillFile();
};

#ifdef __CLIENT
class AnarchyWnd : public CWndNeuz
{
	int page;
	int maxPage;

	CWndButton* useButtons[4];
	CWndButton* pageButtons[2];
	CWndStatic* skillImages[4];

public:
	AnarchyWnd();
	~AnarchyWnd();

	virtual BOOL Initialize(CWndBase* pWndParent = NULL, DWORD nType = MB_OK);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult);
	virtual void OnDraw(C2DRender* p2DRender);
	virtual void OnInitialUpdate();
};
#endif
#endif