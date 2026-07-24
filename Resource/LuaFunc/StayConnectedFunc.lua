tStayCon = {}
tPlayerCount = {}

function addStayOnline(nCount, fExp, fDropItem, fPenya)
	nIndex = #tStayCon + 1
	tStayCon[nIndex] = {}
	tStayCon[nIndex].nCount = nCount
	tStayCon[nIndex].fExp = fExp
	tStayCon[nIndex].fDropItem = fDropItem
	tStayCon[nIndex].fPenya = fPenya
end

function addOnlineCount(nCount, fExp, fDropItem, fPenya)
    nIndex = #tPlayerCount + 1
    tPlayerCount[nIndex] = {}
    tPlayerCount[nIndex].nCount = nCount
    tPlayerCount[nIndex].fExp = fExp
    tPlayerCount[nIndex].fDropItem = fDropItem
    tPlayerCount[nIndex].fPenya = fPenya
end