USE [CHARACTER_01_DBF]
GO

/****** Object:  Table [dbo].[DAILY_QUEST_TBL]    Script Date: 10/10/2021 1:47:09 AM ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

CREATE TABLE [dbo].[DAILY_QUEST_TBL](
	[idPlayer] [varchar](7) NULL,
	[serverindex] [varchar](2) NULL,
	[dwId] [int] NULL,
	[dwNumCompleted] [int] NULL,
	[bClaimed] [int] NULL,
	[tTime] [bigint] NULL,
	[nQuestAmount] [int] NULL
) ON [PRIMARY]
GO


USE [CHARACTER_01_DBF]
GO

/****** Object:  StoredProcedure [dbo].[uspLoadDailyQuest]    Script Date: 10/10/2021 1:47:33 AM ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO




CREATE PROCEDURE [dbo].[uspLoadDailyQuest] 
	@idPlayer CHAR(7),
	@serverindex CHAR(2)
AS
BEGIN
	SET NOCOUNT ON;

	IF NOT EXISTS(SELECT * FROM [DAILY_QUEST_TBL] WHERE [idPlayer] = @idPlayer AND [serverindex] = @serverindex AND @idPlayer != '0000000')
		BEGIN
			INSERT INTO [DAILY_QUEST_TBL] ([idPlayer], [serverindex], [dwId], [dwNumCompleted], [bClaimed], [tTime], [nQuestAmount])
			VALUES (@idPlayer, @serverindex, 0, 0, 0, 0, 0)
	END
	SELECT * FROM [DAILY_QUEST_TBL] WHERE [idPlayer] = @idPlayer AND [serverindex] = @serverindex
END



GO


USE [CHARACTER_01_DBF]
GO

/****** Object:  StoredProcedure [dbo].[uspSaveDailyQuest]    Script Date: 10/10/2021 1:47:48 AM ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO



 
CREATE PROCEDURE [dbo].[uspSaveDailyQuest] 
	@idPlayer CHAR(7),
	@serverindex CHAR(2),
	@dwId int,
	@dwNumCompleted int,
	@bClaimed int,
	@tTime bigint,
	@nQuestAmount int
	AS
BEGIN
	SET NOCOUNT ON;
	UPDATE [DAILY_QUEST_TBL] SET 
		[dwId] = @dwId,
		[dwNumCompleted] = @dwNumCompleted,
		[bClaimed] = @bClaimed,
		[tTime] = @tTime,
		[nQuestAmount] = @nQuestAmount
 WHERE
		[idPlayer] = @idPlayer AND
		[serverindex] = @serverindex
END



GO


