#pragma once
#include "WndNeuz.h"

#ifdef __WIKIPEDIA_MONSTER_DROPLIST
class CWndDropInfo : public CWndNeuz
{
    unsigned long mMonsterID;
    CModelObject* m_modelObj;

    float m_fZoom;
    float m_fRot;
    float m_fRot1;
    CPoint m_ptOld1;
    CPoint m_ptOld;
    D3DXVECTOR3 vecPosTranslate;
    BOOL m_bLButtonDownRot;
    BOOL m_bRButtonDownRot;
    BOOL m_bExecMotion;
    CWndComboBox* pWndComboBoxAnimation;

    LPWNDCTRL m_lpWndMobField;
    float m_fRadius;

public:
    CWndDropInfo();
    ~CWndDropInfo();

    void OnInitialUpdate() override;
    BOOL Initialize(CWndBase* pWndParent = nullptr, DWORD dwStyle = 0) override;
    void OnDestroy() override;
    DWORD GetMonsterID() const;
    void SetMonsterID(DWORD dwMonsterID);
    void ResetModelView();
    void ChangeAnimation();
    BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult) override;
    void OnDraw(C2DRender* p2DRender) override;
    void OnSize(UINT nType, int cx, int cy) override;
    BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) override;
    void OnMouseMove(UINT nFlags, CPoint point) override;
    void OnLButtonDown(UINT nFlags, CPoint point) override;
    void OnLButtonUp(UINT nFlags, CPoint point) override;
    void OnRButtonDown(UINT nFlags, CPoint point) override;
    void OnRButtonUp(UINT nFlags, CPoint point) override;

    void LoadMobModel();
    void RenderMob(C2DRender* p2DRender, CRect lpFace);

    HRESULT RestoreDeviceObjects() override;
    HRESULT InvalidateDeviceObjects() override;
    HRESULT DeleteDeviceObjects() override;
};
#endif