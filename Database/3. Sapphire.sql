USE [master]
GO
EXEC msdb.dbo.sp_delete_database_backuphistory @database_name = N'WEBSITE_DBF'
GO
IF  EXISTS (SELECT name FROM sys.databases WHERE name = N'WEBSITE_DBF')
DROP DATABASE [WEBSITE_DBF]
GO
CREATE DATABASE [WEBSITE_DBF]
GO
ALTER DATABASE [WEBSITE_DBF] SET ANSI_NULL_DEFAULT OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET ANSI_NULLS OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET ANSI_PADDING OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET ANSI_WARNINGS OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET ARITHABORT OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET AUTO_CLOSE OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET AUTO_CREATE_STATISTICS ON 
GO
ALTER DATABASE [WEBSITE_DBF] SET AUTO_SHRINK OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET AUTO_UPDATE_STATISTICS ON 
GO
ALTER DATABASE [WEBSITE_DBF] SET CURSOR_CLOSE_ON_COMMIT OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET CURSOR_DEFAULT  GLOBAL 
GO
ALTER DATABASE [WEBSITE_DBF] SET CONCAT_NULL_YIELDS_NULL OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET NUMERIC_ROUNDABORT OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET QUOTED_IDENTIFIER OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET RECURSIVE_TRIGGERS OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET AUTO_UPDATE_STATISTICS_ASYNC OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET DATE_CORRELATION_OPTIMIZATION OFF 
GO
ALTER DATABASE [WEBSITE_DBF] SET PARAMETERIZATION SIMPLE 
GO
ALTER DATABASE [WEBSITE_DBF] SET  READ_WRITE 
GO
ALTER DATABASE [WEBSITE_DBF] SET RECOVERY SIMPLE 
GO
ALTER DATABASE [WEBSITE_DBF] SET  MULTI_USER 
GO
ALTER DATABASE [WEBSITE_DBF] SET PAGE_VERIFY CHECKSUM  
GO
USE [WEBSITE_DBF]
GO
IF NOT EXISTS (SELECT name FROM sys.filegroups WHERE is_default=1 AND name = N'PRIMARY') ALTER DATABASE [WEBSITE_DBF] MODIFY FILEGROUP [PRIMARY] DEFAULT
GO

USE [ACCOUNT_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_ACCOUNT_TBL_votepoints]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[ACCOUNT_TBL] DROP CONSTRAINT [DF_ACCOUNT_TBL_votepoints]
END

GO

USE [ACCOUNT_DBF]
GO

/****** Object:  Table [dbo].[ACCOUNT_TBL]    Script Date: 08/22/2013 12:07:51 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

ALTER TABLE [dbo].[ACCOUNT_TBL] ADD
	[votepoints] [int] NOT NULL
GO

SET ANSI_PADDING OFF
GO

ALTER TABLE [dbo].[ACCOUNT_TBL] ADD  CONSTRAINT [DF_ACCOUNT_TBL_votepoints]  DEFAULT ((0)) FOR [votepoints]
GO

USE [ACCOUNT_DBF]
GO

/****** Object:  Table [dbo].[ACCOUNT_TBL_DETAIL]    Script Date: 05/07/2013 12:23:49 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

ALTER TABLE [dbo].[ACCOUNT_TBL_DETAIL] ADD
	[secretquestion] [smallint] NULL,
	[secretanswer] [varchar](50) NULL,
	[birthday] [varchar](10) NULL,
	[latestpassword] [varchar](32) NULL,
	[BanReason] [varchar](50) NULL,
	[regIP] [varchar](39) NULL,
	[lang] [varchar](3) NULL

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

/****** Object:  StoredProcedure [dbo].[checkDatabaseConnection]    Script Date: 08/22/2013 12:03:32 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[checkDatabaseConnection]') AND type in (N'P', N'PC'))
DROP PROCEDURE [dbo].[checkDatabaseConnection]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  StoredProcedure [dbo].[checkDatabaseConnection]    Script Date: 08/22/2013 12:03:32 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[checkDatabaseConnection]
AS
BEGIN
	SET NOCOUNT ON;
	IF (EXISTS(SELECT * FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_NAME = 'web_news'))
	BEGIN
		RETURN 1
	END
	ELSE
		RETURN 0
END
GO

USE [ACCOUNT_DBF]
GO

/****** Object:  StoredProcedure [dbo].[usp_createAccount]    Script Date: 08/22/2013 12:08:16 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[usp_createAccount]') AND type in (N'P', N'PC'))
DROP PROCEDURE [dbo].[usp_createAccount]
GO

USE [ACCOUNT_DBF]
GO

/****** Object:  StoredProcedure [dbo].[usp_createAccount]    Script Date: 08/22/2013 12:08:16 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO


CREATE proc [dbo].[usp_createAccount]
@account varchar(32),
@pw varchar(32),
@cash int = 0,
@email varchar(100) = '',
@gefra smallint = 0,
@geant varchar(50),
@birthday varchar(10),
@ip varchar(39),
@lang varchar(3)
as
set nocount on
set xact_abort on

if not exists (select * from ACCOUNT_TBL where account = @account)
begin


	begin tran
	INSERT ACCOUNT_TBL(account,password,isuse,member,id_no1,id_no2,realname,OldPassword,cash)
	VALUES(@account, @pw, 'T', 'A', @pw, @pw, 'P',@pw, @cash)
	INSERT ACCOUNT_TBL_DETAIL(account,gamecode,tester,m_chLoginAuthority,regdate,BlockTime,EndTime,WebTime,isuse,secession, email,secretquestion,secretanswer,birthday,regIP)
	VALUES(@account,'A000','2','F',GETDATE(),CONVERT(CHAR(8),GETDATE()-1,112),CONVERT(CHAR(8),DATEADD(year,10,GETDATE()),112),CONVERT(CHAR(8),GETDATE()-1,112),'T',NULL, @email, @gefra, @geant, @birthday,@ip)

	if @@error <> 0
	begin
		rollback tran
		select -1
	end
	else
	begin
		commit tran
		select 1
	end
end
else
begin
	select 0
end


GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_SHOP_CATEGORIES_MAIN_active]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[SHOP_CATEGORIES_MAIN] DROP CONSTRAINT [DF_SHOP_CATEGORIES_MAIN_active]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[SHOP_CATEGORIES_MAIN]    Script Date: 08/22/2013 12:05:16 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[SHOP_CATEGORIES_MAIN]') AND type in (N'U'))
DROP TABLE [dbo].[SHOP_CATEGORIES_MAIN]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[SHOP_CATEGORIES_MAIN]    Script Date: 08/22/2013 12:05:16 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[SHOP_CATEGORIES_MAIN](
	[mid] [int] NOT NULL,
	[name] [varchar](255) NOT NULL,
	[active] [tinyint] NOT NULL,
 CONSTRAINT [PK_SHOP_CATEGORIES_MAIN] PRIMARY KEY CLUSTERED 
(
	[mid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

EXEC sys.sp_addextendedproperty @name=N'MS_Description', @value=N'Hauptkategorien des Websiteshops' , @level0type=N'SCHEMA',@level0name=N'dbo', @level1type=N'TABLE',@level1name=N'SHOP_CATEGORIES_MAIN'
GO

ALTER TABLE [dbo].[SHOP_CATEGORIES_MAIN] ADD  CONSTRAINT [DF_SHOP_CATEGORIES_MAIN_active]  DEFAULT ((0)) FOR [active]
GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_SHOP_CATEGORIES_SUB_active]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[SHOP_CATEGORIES_SUB] DROP CONSTRAINT [DF_SHOP_CATEGORIES_SUB_active]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[SHOP_CATEGORIES_SUB]    Script Date: 08/22/2013 12:05:09 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[SHOP_CATEGORIES_SUB]') AND type in (N'U'))
DROP TABLE [dbo].[SHOP_CATEGORIES_SUB]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[SHOP_CATEGORIES_SUB]    Script Date: 08/22/2013 12:05:09 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[SHOP_CATEGORIES_SUB](
	[mid] [int] NOT NULL,
	[sid] [int] NOT NULL,
	[name] [varchar](255) NOT NULL,
	[active] [tinyint] NOT NULL,
 CONSTRAINT [PK_SHOP_CATEGORIES_SUB] PRIMARY KEY CLUSTERED 
(
	[sid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

EXEC sys.sp_addextendedproperty @name=N'MS_Description', @value=N'Unterkategorien des Websiteshops' , @level0type=N'SCHEMA',@level0name=N'dbo', @level1type=N'TABLE',@level1name=N'SHOP_CATEGORIES_SUB'
GO

ALTER TABLE [dbo].[SHOP_CATEGORIES_SUB] ADD  CONSTRAINT [DF_SHOP_CATEGORIES_SUB_active]  DEFAULT ((0)) FOR [active]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  StoredProcedure [dbo].[checkDatabaseConnection]    Script Date: 08/22/2013 12:03:32 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[checkDatabaseConnection]') AND type in (N'P', N'PC'))
DROP PROCEDURE [dbo].[checkDatabaseConnection]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  StoredProcedure [dbo].[checkDatabaseConnection]    Script Date: 08/22/2013 12:03:32 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[checkDatabaseConnection]
AS
BEGIN
	SET NOCOUNT ON;
	IF (EXISTS(SELECT * FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_NAME = 'web_news'))
	BEGIN
		RETURN 1
	END
	ELSE
		RETURN 0
END
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_BANS]    Script Date: 08/22/2013 12:05:56 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_BANS]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_BANS]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_BANS]    Script Date: 08/22/2013 12:05:56 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_BANS](
	[banid] [int] IDENTITY(1,1) NOT NULL,
	[account] [varchar](16) NOT NULL,
	[before] [int] NOT NULL,
	[now] [int] NOT NULL,
	[byadmin] [varchar](16) NOT NULL,
	[datetime] [datetime] NOT NULL,
	[reason] [text] NOT NULL
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_DONATIONS]    Script Date: 08/22/2013 12:05:51 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_DONATIONS]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_DONATIONS]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_DONATIONS]    Script Date: 08/22/2013 12:05:51 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_DONATIONS](
	[id] [int] IDENTITY(1,1) NOT NULL,
	[key] [varchar](32) NOT NULL,
	[type] [smallint] NOT NULL,
	[state] [smallint] NOT NULL,
	[account] [varchar](16) NOT NULL,
	[worth] [real] NOT NULL,
	[points] [int] NOT NULL,
	[timestamp] [int] NOT NULL,
	[fieldAlfa] [varchar](255) NULL,
	[fieldBravo] [varchar](255) NULL,
 CONSTRAINT [PK_DONATIONLOGS] PRIMARY KEY CLUSTERED 
(
	[key] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_web_giftlogs_itemcurrency]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[LOG_GIFTS] DROP CONSTRAINT [DF_web_giftlogs_itemcurrency]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_GIFTS]    Script Date: 08/22/2013 12:05:45 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_GIFTS]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_GIFTS]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_GIFTS]    Script Date: 08/22/2013 12:05:45 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_GIFTS](
	[giftid] [int] IDENTITY(1,1) NOT NULL,
	[item] [int] NOT NULL,
	[accfrom] [varchar](50) NOT NULL,
	[accto] [varchar](50) NOT NULL,
	[charto] [varchar](50) NULL,
	[datetime] [datetime] NOT NULL,
	[itemname] [varchar](255) NULL,
	[itemcount] [int] NULL,
	[itemworth] [int] NULL,
	[itemcurrency] [tinyint] NOT NULL,
 CONSTRAINT [PK_rev3_giftlogs] PRIMARY KEY CLUSTERED 
(
	[giftid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

ALTER TABLE [dbo].[LOG_GIFTS] ADD  CONSTRAINT [DF_web_giftlogs_itemcurrency]  DEFAULT ((0)) FOR [itemcurrency]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_ITEMS]    Script Date: 08/22/2013 12:05:39 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_ITEMS]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_ITEMS]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_ITEMS]    Script Date: 08/22/2013 12:05:39 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_ITEMS](
	[ID] [int] NOT NULL,
	[Name] [varchar](255) NOT NULL,
	[Command] [text] NULL,
	[Image] [varchar](255) NULL,
	[Cost] [int] NOT NULL,
	[Level] [int] NOT NULL,
	[Job] [int] NOT NULL
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_LOGIN]    Script Date: 08/22/2013 12:05:34 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_LOGIN]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_LOGIN]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_LOGIN]    Script Date: 08/22/2013 12:05:34 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_LOGIN](
	[id] [int] IDENTITY(1,1) NOT NULL,
	[account] [varchar](16) NOT NULL,
	[ip] [varchar](40) NOT NULL,
	[host] [varchar](255) NOT NULL,
	[timestamp] [int] NOT NULL,
 CONSTRAINT [PK_LOG_LOGIN] PRIMARY KEY CLUSTERED 
(
	[id] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

EXEC sys.sp_addextendedproperty @name=N'MS_Description', @value=N'Hier werden die Logins auf der Website geloggt.' , @level0type=N'SCHEMA',@level0name=N'dbo', @level1type=N'TABLE',@level1name=N'LOG_LOGIN'
GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_web_buylogs_itemcurrency]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[LOG_PURCHASES] DROP CONSTRAINT [DF_web_buylogs_itemcurrency]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_PURCHASES]    Script Date: 08/22/2013 12:05:28 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_PURCHASES]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_PURCHASES]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_PURCHASES]    Script Date: 08/22/2013 12:05:28 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_PURCHASES](
	[bid] [int] IDENTITY(1,1) NOT NULL,
	[item] [int] NOT NULL,
	[account] [varchar](50) NOT NULL,
	[datetime] [datetime] NOT NULL,
	[itemname] [varchar](255) NULL,
	[itemcount] [int] NULL,
	[itemworth] [int] NULL,
	[itemcurrency] [tinyint] NOT NULL,
 CONSTRAINT [PK_rev3_buylogs] PRIMARY KEY CLUSTERED 
(
	[bid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

ALTER TABLE [dbo].[LOG_PURCHASES] ADD  CONSTRAINT [DF_web_buylogs_itemcurrency]  DEFAULT ((0)) FOR [itemcurrency]
GO

USE [WEBSITE_DBF]
GO

SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_SENDITEM](
	[sid] [int] IDENTITY(1,1) NOT NULL,
	[von] [varchar](50) NOT NULL,
	[an] [varchar](50) NOT NULL,
	[itemname] [varchar](50) NOT NULL,
	[count] [int] NOT NULL,
	[upgrade] [int] NOT NULL,
	[element] [int] NOT NULL,
	[elementupgrade] [int] NOT NULL,
	[piercing] [int] NOT NULL,
 CONSTRAINT [web_senditemlogs] PRIMARY KEY CLUSTERED 
(
	[sid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_VOTE]    Script Date: 08/22/2013 12:05:22 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[LOG_VOTE]') AND type in (N'U'))
DROP TABLE [dbo].[LOG_VOTE]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[LOG_VOTE]    Script Date: 08/22/2013 12:05:22 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOG_VOTE](
	[id] [int] IDENTITY(1,1) NOT NULL,
	[account] [varchar](16) NULL,
	[character] [varchar](16) NOT NULL,
	[ip] [varchar](40) NOT NULL,
	[toplist] [smallint] NOT NULL,
	[timestamp] [int] NOT NULL,
 CONSTRAINT [PK_VOTE] PRIMARY KEY CLUSTERED 
(
	[id] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

EXEC sys.sp_addextendedproperty @name=N'MS_Description', @value=N'Logs für das Voteskript' , @level0type=N'SCHEMA',@level0name=N'dbo', @level1type=N'TABLE',@level1name=N'LOG_VOTE'
GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_SHOP_ITEMLIST_currency]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[SHOP_ITEMLIST] DROP CONSTRAINT [DF_SHOP_ITEMLIST_currency]
END

GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_SHOP_ITEMLIST_priceVP]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[SHOP_ITEMLIST] DROP CONSTRAINT [DF_SHOP_ITEMLIST_priceVP]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[SHOP_ITEMLIST]    Script Date: 08/22/2013 12:05:00 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[SHOP_ITEMLIST]') AND type in (N'U'))
DROP TABLE [dbo].[SHOP_ITEMLIST]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[SHOP_ITEMLIST]    Script Date: 08/22/2013 12:05:00 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[SHOP_ITEMLIST](
	[mid] [int] IDENTITY(1,1) NOT NULL,
	[itemid] [int] NOT NULL,
	[name] [varchar](100) NOT NULL,
	[description] [varchar](200) NOT NULL,
	[priceDP] [int] NOT NULL,
	[count] [int] NOT NULL,
	[category] [int] NOT NULL,
	[icon] [varchar](100) NOT NULL,
	[effects] [text] NULL,
	[currency] [tinyint] NULL,
	[priceVP] [int] NOT NULL
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

ALTER TABLE [dbo].[SHOP_ITEMLIST] ADD  CONSTRAINT [DF_SHOP_ITEMLIST_currency]  DEFAULT (NULL) FOR [currency]
GO

ALTER TABLE [dbo].[SHOP_ITEMLIST] ADD  CONSTRAINT [DF_SHOP_ITEMLIST_priceVP]  DEFAULT ((0)) FOR [priceVP]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[TICKET_POSTS]    Script Date: 08/22/2013 12:04:52 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[TICKET_POSTS]') AND type in (N'U'))
DROP TABLE [dbo].[TICKET_POSTS]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[TICKET_POSTS]    Script Date: 08/22/2013 12:04:52 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[TICKET_POSTS](
	[tid] [int] NOT NULL,
	[id] [int] IDENTITY(1,1) NOT NULL,
	[account] [varchar](16) NOT NULL,
	[text] [text] NOT NULL,
	[ip] [varchar](15) NOT NULL,
	[time] [int] NOT NULL,
 CONSTRAINT [PK_TICKET_POSTS] PRIMARY KEY CLUSTERED 
(
	[id] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[TICKET_THREADS]    Script Date: 08/22/2013 12:04:32 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[TICKET_THREADS]') AND type in (N'U'))
DROP TABLE [dbo].[TICKET_THREADS]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[TICKET_THREADS]    Script Date: 08/22/2013 12:04:32 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[TICKET_THREADS](
	[id] [int] IDENTITY(1,1) NOT NULL,
	[title] [varchar](255) NOT NULL,
	[text] [text] NOT NULL,
	[account] [varchar](16) NOT NULL,
	[ip] [varchar](15) NOT NULL,
	[time] [int] NOT NULL,
	[status] [smallint] NOT NULL,
	[byadmin] [varchar](16) NULL,
	[byadminip] [varchar](15) NULL,
	[modtime] [int] NULL,
 CONSTRAINT [PK_TICKET_THREADS] PRIMARY KEY CLUSTERED 
(
	[id] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[VALIDATE]    Script Date: 08/22/2013 12:04:20 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[VALIDATE]') AND type in (N'U'))
DROP TABLE [dbo].[VALIDATE]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[VALIDATE]    Script Date: 08/22/2013 12:04:20 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[VALIDATE](
	[key] [varchar](32) NOT NULL,
	[type] [smallint] NOT NULL,
	[account] [varchar](255) NOT NULL,
	[timestamp] [int] NOT NULL,
	[fieldAlfa] [varchar](255) NULL,
	[fieldBravo] [varchar](255) NULL,
	[fieldCharlie] [varchar](255) NULL,
	[fieldDelta] [varchar](10) NULL,
	[fieldEcho] [int] NULL,
	[fieldFoxtrot] [varchar](39) NULL,
 CONSTRAINT [PK_VALIDATE] PRIMARY KEY CLUSTERED 
(
	[key] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

EXEC sys.sp_addextendedproperty @name=N'MS_Description', @value=N'Validierungstabelle' , @level0type=N'SCHEMA',@level0name=N'dbo', @level1type=N'TABLE',@level1name=N'VALIDATE'
GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_rev3_downloads_clicks]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[web_downloads] DROP CONSTRAINT [DF_rev3_downloads_clicks]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_downloads]    Script Date: 08/22/2013 12:04:14 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[web_downloads]') AND type in (N'U'))
DROP TABLE [dbo].[web_downloads]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_downloads]    Script Date: 08/22/2013 12:04:14 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[web_downloads](
	[dlid] [int] IDENTITY(1,1) NOT NULL,
	[title] [varchar](50) NOT NULL,
	[description] [varchar](200) NOT NULL,
	[link] [varchar](100) NOT NULL,
	[datetime] [datetime] NOT NULL,
	[clicks] [int] NOT NULL,
 CONSTRAINT [PK_rev3_downloads] PRIMARY KEY CLUSTERED 
(
	[dlid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

ALTER TABLE [dbo].[web_downloads] ADD  CONSTRAINT [DF_rev3_downloads_clicks]  DEFAULT ((0)) FOR [clicks]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_faq]    Script Date: 08/22/2013 12:04:08 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[web_faq]') AND type in (N'U'))
DROP TABLE [dbo].[web_faq]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_faq]    Script Date: 08/22/2013 12:04:08 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

CREATE TABLE [dbo].[web_faq](
	[faqid] [int] NOT NULL,
	[question] [text] NOT NULL,
	[answer] [text] NOT NULL
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

USE [WEBSITE_DBF]
GO

IF  EXISTS (SELECT * FROM dbo.sysobjects WHERE id = OBJECT_ID(N'[DF_rev3_news_views]') AND type = 'D')
BEGIN
ALTER TABLE [dbo].[web_news] DROP CONSTRAINT [DF_rev3_news_views]
END

GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_news]    Script Date: 08/22/2013 12:04:02 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[web_news]') AND type in (N'U'))
DROP TABLE [dbo].[web_news]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_news]    Script Date: 08/22/2013 12:04:02 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[web_news](
	[nid] [int] IDENTITY(1,1) NOT NULL,
	[title] [varchar](50) NOT NULL,
	[text] [text] NOT NULL,
	[category] [int] NOT NULL,
	[author] [varchar](50) NOT NULL,
	[datetime] [datetime] NOT NULL,
	[views] [int] NOT NULL,
	[forenlink] [text] NULL,
 CONSTRAINT [PK_rev3_news] PRIMARY KEY CLUSTERED 
(
	[nid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

ALTER TABLE [dbo].[web_news] ADD  CONSTRAINT [DF_rev3_news_views]  DEFAULT ((0)) FOR [views]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_newscategories]    Script Date: 08/22/2013 12:03:55 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[web_newscategories]') AND type in (N'U'))
DROP TABLE [dbo].[web_newscategories]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_newscategories]    Script Date: 08/22/2013 12:03:55 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[web_newscategories](
	[ncatid] [int] IDENTITY(1,1) NOT NULL,
	[title] [varchar](50) NOT NULL,
	[icon] [varchar](50) NOT NULL,
 CONSTRAINT [PK_rev3_newscategories] PRIMARY KEY CLUSTERED 
(
	[ncatid] ASC
)WITH (PAD_INDEX  = OFF, STATISTICS_NORECOMPUTE  = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS  = ON, ALLOW_PAGE_LOCKS  = ON) ON [PRIMARY]
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_rules]    Script Date: 08/22/2013 12:03:45 ******/
IF  EXISTS (SELECT * FROM sys.objects WHERE object_id = OBJECT_ID(N'[dbo].[web_rules]') AND type in (N'U'))
DROP TABLE [dbo].[web_rules]
GO

USE [WEBSITE_DBF]
GO

/****** Object:  Table [dbo].[web_rules]    Script Date: 08/22/2013 12:03:45 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

CREATE TABLE [dbo].[web_rules](
	[id] [int] NOT NULL,
	[paragraph] [text] NOT NULL,
	[text] [text] NOT NULL,
	[datetime] [int] NULL,
	[list] [int] NULL
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO

