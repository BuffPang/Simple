tStayCon = {}
function AddStayCon(nCount, fExp, fDropItem, fPenya)
	local nIndex = #tStayCon + 1
	tStayCon[nIndex] = {}
	tStayCon[nIndex].nCount = nCount
	tStayCon[nIndex].fExp = fExp
	tStayCon[nIndex].fDropItem = fDropItem
	tStayCon[nIndex].fPenya = fPenya
end

tPlayerCount = {}
function AddPlayerCon(nCount, fExp, fDropItem, fPenya)
	local nIndex = #tPlayerCount + 1
	tPlayerCount[nIndex] = {}
	tPlayerCount[nIndex].nCount = nCount
	tPlayerCount[nIndex].fExp = fExp
	tPlayerCount[nIndex].fDropItem = fDropItem
	tPlayerCount[nIndex].fPenya = fPenya
end	

AddStayCon(60000, 0.02, 0, 0)
AddStayCon(3600000, 0.04, 0, 0)
AddStayCon(5400000, 0.06, 0, 0)
AddStayCon(7200000, 0.08, 0, 0)
AddStayCon(9000000, 0.10, 0, 0)
AddStayCon(10800000, 0.12, 0, 0)
AddStayCon(14400000, 0.15, 0, 0)
AddStayCon(16200000, 0.18, 0, 0)
AddStayCon(18000000, 0.21, 0, 0)
AddStayCon(19800000, 0.25, 0, 0)

AddPlayerCon(1, 0, 0, 0.02)
AddPlayerCon(20, 0, 0.02, 0.02)
AddPlayerCon(35, 0, 0.02, 0.06)
AddPlayerCon(50, 0, 0.04, 0.08)
AddPlayerCon(75, 0, 0.07, 0.1)
AddPlayerCon(100, 0, 0.08, 0.125)
AddPlayerCon(125, 0, 0.1, 0.13)
AddPlayerCon(150, 0, 0.11, 0.15)
AddPlayerCon(175, 0, 0.12, 0.16)
AddPlayerCon(200, 0, 0.13, 0.17)
AddPlayerCon(225, 0, 0.14, 0.18)
AddPlayerCon(250, 0, 0.15, 0.20)
AddPlayerCon(300, 0, 0.18, 0.22)