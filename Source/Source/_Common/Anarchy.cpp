#include "StdAfx.h"
#include "Anarchy.h"

#ifdef __Anarchy
Anarchy AnarchyManage::ana;
#ifdef __DBSERVER
AnarchyDBController AnarchyManage::controller;
#endif

bool AnarchyManage::loadAnarchySkillFile()
{
	CScanner s;
	if (!s.Load("Anarchy.txt"))
		return false;

	ana.anarchyList.clear();

	s.GetToken();
	while (s.tok != FINISHED)
	{
		if (s.Token == _T("AnarchySkills"))
		{
			s.GetToken();
			unsigned long id = s.GetNumber();
			while (*s.token != '}')
			{
				AnarchySkillParameter pSkill;
				pSkill.skillId = id;
				s.GetToken();
				pSkill.name = s.Token;
				pSkill.cost = s.GetInt64();
				pSkill.timeLasting = s.GetNumber();
				pSkill.bonus[0].dst = s.GetNumber();
				pSkill.bonus[0].adj = s.GetNumber();
				pSkill.bonus[1].dst = s.GetNumber();
				pSkill.bonus[1].adj = s.GetNumber();
				s.GetToken();
				pSkill.description = s.Token;
				s.GetToken();
				pSkill.icon = s.Token;
				pSkill.stackable = (s.GetNumber() != 0) ? true : false;

				ana.anarchyList.push_back(std::move(pSkill));
				id = s.GetNumber();
			}
		}
		else
		{
			break;
		}
	}
	ana.runningSkills.reserve(ana.anarchyList.size());
#ifdef __DBSERVER
	initDb();
#endif
	return true;

}

#ifdef __DBSERVER
void AnarchyManage::initDb()
{
	controller.CreateDbHandler(MIN(1));
}
#endif

size_t Anarchy::listSize() const
{
	return anarchyList.size();
}

bool Anarchy::findRunningSkill(const unsigned long id) const
{
	return std::find_if(runningSkills.cbegin(), runningSkills.cend(), [&id](const AnarchySkillOn& onSkill) -> bool {
		return onSkill.skillId == id; }) != runningSkills.end();
}

const AnarchySkillParameter& Anarchy::findSkillInfo(const unsigned long skill)
{
	const std::vector<AnarchySkillParameter>::const_iterator it = std::find_if(anarchyList.begin(), anarchyList.end(), [&skill](const AnarchySkillParameter& param) -> bool
	{
		return skill == param.skillId;
	});
	if (it != anarchyList.end())
		return *it;

	return AnarchySkillParameter();
}

void Anarchy::serializeRunningSkills(CAr &ar)
{
	if (ar.IsStoring())
	{
		ar << runningSkills.size();
		for (std::vector<AnarchySkillOn>::const_iterator it = runningSkills.begin(); it != runningSkills.end(); ++it)
		{
			ar << it->skillId;
#ifndef __DBSERVER
			ar << it->tickEnd - g_tmCurrent;
#else
			ar << it->tickEnd;
#endif
		}
	}
	else
	{
		size_t size;
		ar >> size;
		unsigned long skillId;
		long long tickEnd;

#ifdef __CLIENT
		runningSkills.clear();
#endif

		for (int i = 0; i < size; ++i)
		{
			ar >> skillId >> tickEnd;
#ifndef __DBSERVER
			runningSkills.push_back({ skillId, g_tmCurrent + tickEnd });
#else
			runningSkills.push_back({ skillId, tickEnd });
#endif
		}
	}
}



void Anarchy::iterator(std::function<void(const std::vector<AnarchySkillParameter>::const_iterator it)> && func)
{
	for (std::vector<AnarchySkillParameter>::const_iterator it = anarchyList.begin(); it != anarchyList.end(); ++it)
		func(it);
}

#ifndef __DBSERVER
void Anarchy::processAnarchy()
{
	for (std::vector<AnarchySkillOn>::iterator it = runningSkills.begin(); it != runningSkills.end(); )
	{
		if (g_tmCurrent > it->tickEnd)
			it = runningSkills.erase(it);
		else
			++it;
	}
}
#endif


#ifdef __DBSERVER
AnarchySkillOn& Anarchy::lastAddedSkill(){
	return runningSkills[runningSkills.size() - 1];
}


void AnarchyDBController::OnTimer()
{
	Anarchy& instance = AnarchyManage::getAnarchy();
	for (std::vector<AnarchySkillOn>::iterator it = instance.runningSkills.begin(); it != instance.runningSkills.end(); )
	{
		if (--it->tickEnd < 0)
		{
			GetQueryObject()->Execute("AnarchyRemoveSkill %d, %d", g_appInfo.dwSys, it->skillId);
			it = instance.runningSkills.erase(it);
		}
		else
			++it;
	}
	GetQueryObject()->Execute("AnarchyOnTimer %d", g_appInfo.dwSys); // - 60k
}

bool AnarchyDBController::addSkill(const unsigned long skillId)
{
	Anarchy& instance = AnarchyManage::getAnarchy();
	for (std::vector<AnarchySkillOn>::iterator it = instance.runningSkills.begin(); it != instance.runningSkills.end(); ++it)
	{
		if (it->skillId == skillId)
		{
			const AnarchySkillParameter& skillParam = instance.findSkillInfo(skillId);
			if (!skillParam.isEmpty() && skillParam.isStackable())
			{
				it->tickEnd += skillParam.timeLasting;
				GetQueryObject()->Execute("AnarchyUpdateTick %d, %d, %d", g_appInfo.dwSys, it->skillId, it->tickEnd);
				return true;
			}
		}
	}

	const AnarchySkillParameter& skill = instance.findSkillInfo(skillId);
	if (!skill.isEmpty())
	{
		instance.runningSkills.push_back({ skillId, skill.timeLasting });
		AnarchySkillOn& lastAddedSkill = instance.lastAddedSkill();
		GetQueryObject()->Execute("AnarchyAddSkill %d, %d, %d", g_appInfo.dwSys, lastAddedSkill.skillId, lastAddedSkill.tickEnd);
		return true;
	}
	return false;
}
void AnarchyDBController::Handler(const LPDB_OVERLAPPED_PLUS pov, const DWORD dwCompletionKey)
{
	switch (pov->nQueryMode)
	{
		case eInit:
		{
			CDPTrans::GetInstance()->sendAnarchy(dwCompletionKey);
			break;
		}
		case eAnarchySkillUse:
		{
			unsigned long skillId;
			CAr ar(pov->lpBuf, pov->uBufSize);
			ar >> skillId;

			addSkill(skillId);
			break;
		}
		default: break;
	}
}

void AnarchyDBController::restoreRunningSkills()
{
	CQuery* pQuery	= CreateQuery();
	if( !pQuery )
		return;

	if (!pQuery->Execute("uspAnarchyRestore %d", g_appInfo.dwSys))
	{
		Error("couldn't execute uspAnarchyRestore");
		return;
	}

	Anarchy& instance = AnarchyManage::getAnarchy();
	while (pQuery->Fetch())
	{
		AnarchySkillOn s;
		s.skillId = pQuery->GetInt("id");
		s.tickEnd = static_cast<unsigned long>(pQuery->GetInt("timeLasting"));
		instance.runningSkills.emplace_back(std::move(s));
		
	}
	SAFE_DELETE( pQuery );	
	return;	
}


bool AnarchyDBController::postMessage(const int nQuery, BYTE* lpBuf, const int nBufSize, const DWORD dwCompletionKey)
{
	LPDB_OVERLAPPED_PLUS pov = new DB_OVERLAPPED_PLUS;
	if (lpBuf)
	{
		if (nBufSize < 0 || nBufSize >(1024 * 1024))
		{
			Error("PostRequest nBufSize error. nQuery[%d], nBufSize[%d]", nQuery, nBufSize);
			if (pov){ delete pov; }
			return false;
		}
		pov->lpBuf = new BYTE[nBufSize];
		::memset(pov->lpBuf, 0, nBufSize);

		::memcpy(pov->lpBuf, lpBuf, nBufSize);
		pov->uBufSize = nBufSize;
	}

	pov->nQueryMode = nQuery;
	const bool result = ::PostQueuedCompletionStatus(getIocp(), 1, dwCompletionKey, &pov->Overlapped);
	return result;
}

#endif



#ifdef __CLIENT
#include "ResData.h"
#include "DPClient.h"
extern CDPClient g_DPlay;

AnarchyWnd::AnarchyWnd() : page(0), maxPage(0)
{
}

AnarchyWnd::~AnarchyWnd()
{
}

BOOL AnarchyWnd::Initialize(CWndBase * pWndParent, DWORD)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_ANARCHY, 0, CPoint(0, 0), pWndParent);
}

BOOL AnarchyWnd::OnChildNotify(const UINT message, const UINT nID, LRESULT * pLResult)
{
	int sendAnarchy = 0;
	switch (nID)
	{
		case WIDC_BUTTON1:
			if (--page < 0)
				page = maxPage - 1;
			break;
		case WIDC_BUTTON2:
			if (++page > maxPage - 1)
				page = 0;
			break;
		case WIDC_BUTTON12:
			sendAnarchy = 1;
			break;
		case WIDC_BUTTON13:
			sendAnarchy = 2;
			break;
		case WIDC_BUTTON14:
			sendAnarchy = 3;
			break;
		case WIDC_BUTTON15:
			sendAnarchy = 4;
			break;
		default: 
			break;
	}
	if (sendAnarchy != 0)
	{
		sendAnarchy = (sendAnarchy + (page * 4)) -1;
		const Anarchy& inst = AnarchyManage::getAnarchy();
		if (sendAnarchy < inst.anarchyList.size())
			g_DPlay.sendAnarchySkill(inst.anarchyList[sendAnarchy].skillId);
		else
			g_WndMng.PutString("Invalid.");

		Destroy();
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

void AnarchyWnd::OnDraw(C2DRender *p2DRender)
{
	const Anarchy& inst = AnarchyManage::getAnarchy();

	int vecPos = page * 4; 
	for (int nCount = 0; nCount < 4 && vecPos < inst.anarchyList.size(); ++nCount, ++vecPos)
	{
		const AnarchySkillParameter& skillParam = inst.anarchyList[vecPos];
		const CRect rc = skillImages[nCount]->GetWndRect();
		const long long perinCount = skillParam.cost / 100000000;
		const long long remaining = skillParam.cost % 100000000;

		std::string costValue = std::to_string(perinCount);
		costValue += " Perin ";
		costValue += std::to_string(remaining);
		costValue += " Penya";

		if (g_pPlayer && g_pPlayer->GetTotalGold() > skillParam.cost)
		{
			p2DRender->TextOut(rc.right + 2, rc.top + 2, skillParam.name.c_str(), 0xff000000);
			p2DRender->TextOut(rc.right + 2, rc.top + 14, costValue.c_str(), 0xff000000);
		}
		else
		{
			// Todo -> Strikeout
			p2DRender->TextOut(rc.right + 2, rc.top + 2, skillParam.name.c_str(), 0xffff0000);
			p2DRender->TextOut(rc.right + 2, rc.top + 14, costValue.c_str(), 0xffff0000);
		}
		CTexture* image = m_textureMng.AddTexture(g_Neuz.m_pd3dDevice, MakePath(DIR_ICON, skillParam.icon.c_str()), 0xffff00ff, true);
		if (image)
			image->Render(p2DRender, CPoint(rc.left, rc.top), 255);
	}

	CRect rect = GetClientRect();
	std::string temp = std::to_string(page + 1);
	temp += " / ";
	temp += std::to_string(maxPage);
	p2DRender->TextOut((rect.right / 2) - 5, rect.bottom - 20, temp.c_str(), 0xff000000);
}

void AnarchyWnd::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	const Anarchy& inst = AnarchyManage::getAnarchy();
	maxPage = (inst.listSize() / 4) + ((inst.listSize()) % 4 > 0 ? 1 : 0);

	for (int i = 0; i < 4; ++i)
		useButtons[i] = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_BUTTON12 + i));

	pageButtons[0] = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_BUTTON1));
	pageButtons[1] = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_BUTTON2));

	skillImages[0] = dynamic_cast<CWndStatic*>(GetDlgItem(WIDC_STATIC));
	skillImages[1] = dynamic_cast<CWndStatic*>(GetDlgItem(WIDC_STATIC1));
	skillImages[2] = dynamic_cast<CWndStatic*>(GetDlgItem(WIDC_STATIC2));
	skillImages[3] = dynamic_cast<CWndStatic*>(GetDlgItem(WIDC_STATIC3));
	skillImages[0]->SetVisible(false);
	skillImages[1]->SetVisible(false);
	skillImages[2]->SetVisible(false);
	skillImages[3]->SetVisible(false);
	MoveParentCenter();
}
#endif
#endif