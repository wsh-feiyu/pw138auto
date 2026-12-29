#ifndef __GNET_HOME_H
#define __GNET_HOME_H

namespace GNET
{


// 错误信息 用在各个 rpc 的返回值 RpcRetcode 中
enum
{
	HOME_ERR_HOMELIMIT_OTHER			= -19,		// 被转移者已有家园
	HOME_ERR_HOMELIMIT_SELF			= -18,		// 自己已有家园
	HOME_ERR_STORE_NOTEMPTY			= -17,		// 仓库非空
	HOME_ERR_PASSWD			= -16,		// 仓库密码错误
	HOME_ERR_CLOSED			= -15,		// 仓库没打开
	HOME_ERR_OP_LOCKING		= -14,		// 操作锁定
	HOME_ERR_OP_COOLING		= -13,		// 操作冷却
	HOME_ERR_STATE		= -12,		// 家园状态不正确
	HOME_ERR_COOLING	= -11,		// 物品冷却中
	HOME_ERR_TIMESTAMP = -10,		// 时间戳错误
	HOME_ERR_INVAL	= -9,			// 参数不合法
	HOME_ERR_EPERM = -8, 			// 没有权限
	HOME_ERR_NOMONEY = -7, 					// 物资不足
	HOME_ERR_PLAYER_NOTFOUND = -6, 			// 没有这个玩家数据
	HOME_ERR_TERRAIN_NOTFOUND = -5, 		// 没有这个地形块
	HOME_ERR_HOME_NOTFOUND = -4, 			// 没有这个家园
	HOME_ERR_WORLD_NOTFOUND = -3, 			// 没有这个世界
	HOME_ERR_EAGAIN = -2, 					// 家园服务器还没准备好，稍候重试
	HOME_ERR_FAILED = -1, 			// 操作失败
	HOME_ERR_SUCCESS = 0			// 操作成功
											// 其他非0值是转发服务器的网络错误或校验失败
};

// 家园状态
enum
{
	HOME_STATE_WORKING		=	0,		// 正常
	HOME_STATE_EDITING		= 1,		// 编辑
	HOME_STATE_FROZEN 		= 2			// 冻结
};

// 家园的人际关系
enum
{
	HOME_ROLE_OWNER = 0,
	HOME_ROLE_SPOUSE,
	HOME_ROLE_FRIEND,
	HOME_ROLE_OTHER,
	HOME_ROLE_COUNT
};

// 家园的房屋锁定设置 用于 GHomeData 和 GHomeDataBrief 的 lockmask
enum
{
	HOME_LOCK_OTHER	 = 0x1,	// 禁止陌生人访问房屋
	HOME_LOCK_FRIEND = 0x2  // 禁止好友访问房屋
};

// 家园的操作权限
enum
{
	HOME_OP_ITEM_EDIT = 0x0001,				// 物品编辑
	HOME_OP_TERRAIN_EDIT = 0x0002,			// 地形编辑
	HOME_OP_MAINTAIN	= 0x0004,			// 本体维护
	HOME_OP_RELET	= 0x0008,				// 冲值				// 以上四个权限可赋予好友

	HOME_OP_END_EDITING = 0x0010,			// 强制结束编辑， 避免无法结束编辑状态，此权限应该只给主人
	HOME_OP_FREEZE = 0x0020,				// 冻结家园
	HOME_OP_MERGE	= 0x0040,				// 合并
	HOME_OP_SPLIT	= 0x0080,				// 拆分
	HOME_OP_ROLE_MANAGE	= 0x0100,			// 人际关系管理
	HOME_OP_HOUSE_MANAGE = 0x0200,			// 房屋管理
	HOME_OP_MSGBOARD_MANAGE = 0x0400,		// 留言板管理
	HOME_OP_SPECIALITEM_MANAGE = 0x0800,	// 特殊物品操作
	HOME_OP_STORAGE	= 0x1000,				// 仓库操作

	HOME_OP_OWNER = 0x00001FFF,				// 主人权限
	HOME_OP_SPOUSE = 0x0000180F,			// 配偶权限
	HOME_OP_FRIEND_DEFAULT = 0x00000000,	// 好友默认权限
	HOME_OP_FRIEND_MASK =	0x0000000F,		// 可赋予好友的权限MASK
	HOME_OP_OTHER = 0x00000000,				// 他人权限
};

enum
{
	HOME_MANAGE_LEASE = 2,
	HOME_MANAGE_MERGE = 3,
	HOME_MANAGE_SPLIT = 4,
	HOME_MANAGE_RELET = 5,
	HOME_MANAGE_STARTEDIT = 6,
	HOME_MANAGE_ENDEDIT = 7,
	HOME_MANAGE_SETFRIEND = 8,
	HOME_MANAGE_RECOVER = 9,
	HOME_MANAGE_FREEZE = 10,
	HOME_MANAGE_DELMSG = 11,
	HOME_MANAGE_SETTING = 12,
	HOME_MANAGE_SWAP = 13,
	HOME_MANAGE_PUTMSG = 14,
	HOME_MANAGE_CLEAN = 15,
	HOME_MANAGE_MOUNT_ANTIQUE = 16,
	HOME_MANAGE_DISMOUNT_ANTIQUE = 17,
	HOME_MANAGE_MOUNT_SHENQI = 18,
	HOME_MANAGE_DISMOUNT_SHENQI = 19,
	HOME_MANAGE_START_SHENQI = 20,
	HOME_MANAGE_STOP_SHENQI = 21,
	HOME_MANAGE_GET_PRODUCT = 22,
	HOME_MANAGE_TRANSFER = 23,
};

enum
{
	HOME_STORAGE_SAVE = 1,
	HOME_STORAGE_GET,
	HOME_STORAGE_VIEW,
	HOME_STORAGE_CHANGE,
	HOME_STORAGE_VIEW2,
	HOME_STORAGE_CHANGE2,		//	Change caused by moving antique or shenqi
	HOME_STORAGE_OPEN,			//	Opening home storage needs password
	HOME_STORAGE_CLOSE,			//	Close home storage
};

enum
{
	HOME_SETTING_LOCK = 0x1,
	HOME_SETTING_INFOOPEN = 0x2,
};


typedef char HOMEWORLDID;	// 家园世界ID

typedef int TERRAINTYPE;	// 地形块种类
enum { TERRAIN_BLOCK = 0, TERRAIN_HE, TERRAIN_VE, TERRAIN_CROSS, TERRAIN_TYPE_COUNT };

typedef short TERRAINSEQ; 	// 序号
typedef int HOMEID;			// 家园ID
typedef int TERRAINID;		// 地形块的统一ID，最高字节是 HOMEWORLDID ，次高字节是 TERRAINTYPE
													// 后二字节是 TERRAINSEQ

inline HOMEWORLDID GetHomeWorldID(int tid)  { return (HOMEWORLDID)(0xff&(tid>>24)); }
inline TERRAINTYPE GetTerrainType(int tid)  { return (TERRAINTYPE)(0xff&(tid>>16)); }
inline TERRAINSEQ  GetTerrainSeq(int tid)   { return (TERRAINSEQ)(0xffff&tid);      }
inline int MakeTID(HOMEWORLDID hwid, TERRAINTYPE ttype, TERRAINSEQ seq )
{ return (((int)hwid)<<24) | seq | (ttype<<16); }

/*
现有几个家园服务器接受的查询或管理协议的简要说明

1. HomeWorldList (rpc) 取得所有家园世界的简要数据
	参数 IntData
		无意义
	返回 HomeWorldListRes

2. HomeSetTerrain (rpc) 编辑地形块数据
	参数 HomeSetTerrainArg
		roleid 角色ID
		saveflag == 1 代表真实修改， saveflag == 0 代表临时存储
		terrains 要修改的 地形块列表
		cost 花费
	返回 RpcRetcode

3. HomeStorageTrade (protocol) 从玩家包裹栏向家园仓库拖物品，返回 HomeStorageTrade_Re ( tradetype == 1 )
   HomeStorageTrade (protocol) 从家园仓库向玩家包裹栏拖物品，返回 HomeStorageTrade_Re ( tradetype == 2 )
   HomeStorageTrade (protocol) 获取仓库，返回 HomeStorageTrade_Re ( tradetype == 3 )
   HomeStorageTrade (protocol) 主动通知客户端仓库变化，返回 HomeStorageTrade_Re ( tradetype == 4 )
   HomeStorageTrade (protocol) 主动通知客户端仓库变化，返回 HomeStorageTrade_Re ( tradetype == 6 ), 神器，古董和产品

4. HomeProductInfoNotice (protocol) 主动通知客户端生产槽的变化

5. RequestHomeInfo (protocol) 请求家园数据， 可能无返回数据(参数不合法或时间戳为最新)
	参数 
		roleid 角色ID
		requesttype 请求数据的类型
		level 请求数据级别
		request 一个请求列表，是一个 GHomeInfoRequest 的列表
			这个RpcData 就是ID和timestamp的组合，ID的意义根据requesttype来确定
	现有用法：
		requesttype == 0 请求家园数据 id 为家园ID
			level == 0 请求简要数据，不包括物品，人际关系等 返回 HomeBriefInfoNotice
			level == 1 请求完整数据	    					返回 HomeInfoNotice
		requesttype == 1 请求地形块数据 id 为地形块ID
			level == 0 请求简要数据，只有时间戳和归属等		返回 HomeTerrainBriefInfoNotice
			level == 1 请求完整数据							返回 HomeTerrainInfoNotice
			level == 2 GS使用，id为地形块(BLOCK)的序号，返回BLOCK及其四边四角的数据	返回同上
			level == 3 请求临时存储数据							返回 HomeTerrainDraftInfoNotice
		requesttype == 2 请求家园玩家数据	id 为玩家ID
			level == 0 请求简要数据，不包括仓库				返回 HomePlayerBriefInfoNotice
			level == 1 请求完整数据							返回 HomePlayerInfoNotice
		requesttype == 3 请求家园留言板	id 为 homeid
			level == 0 请求日志		返回 HomeMessageNotice
			level == 1 请求留言板		返回 HomeMessageNotice
		requesttype == 4 请求家园列表	id 为 homeworld id
			level == 0 		返回 HomeListNotice
		requesttype == 5 请求家园宝物数据 id 为 terrainid	返回 HomeTreasureInfoNotice

	上面几个Notice协议也可能是家园服务器主动通知GS或客户端使用

6. HomeManage (protocol) 家园管理相关
	参数 
		roleid 角色ID
		managetype 管理类型
		hid	家园ID
		param 保留参数
		ids int数组
		cost GHomeItem数组 可能的花费
		后四个参数根据 managetype 来决定如何使用
	返回 HomeMangeRe or HomeChangeRe
	现有用法：
		managetype == 2 购买家园 
			param 是 tid
		managetype == 3 合并家园 												(已取消）
			ids 是要合并的家园ID数组
		managetype == 4 拆分家园 												(已取消)
			hid 是要拆分的家园ID
			param 是要拆成的家园数
			ids 是拆分后的地形块列表，-1 隔开
				例如 家园4（包括地形1，2，3，4） 要拆成三块，分别包括(1,2),(3),(4)
				参数 hid = 4, param = 3, ids = [1, 2, -1, 3, -1, 4]
		managetype == 5 家园冲值
			hid 是要冲值的家园ID
		managetype == 6 开始编辑家园	
			hid 是要编辑的家园ID
		managetype == 7 结束编辑家园
			hid 是要结束编辑的家园
			param 是强制标志， param == 1 时（roleid 必须是主人) 强制结束编辑
		managetype == 8 设置家园人际关系
			hid 是知道的家园ID
			param 是配偶的角色ID, param<=0 代表空
			ids 是密友的[角色ID->权限]列表，最多三组, 例如 [1989, 0, 64, 3]
		managetype == 9 解冻家园
			hid 是要解冻的家园ID
		managetype == 10 冻结家园
			hid 是要冻结的家园ID
		managetype == 11 家园主人删除留言
			hid 是指定的家园ID
			param 是 messagetype (0:日志, 1:留言板)
			ids 是留言板中要删除的留言ID列表
		managetype == 12 家园主人设置家园参数
			hid 是指定的家园ID
			param 是 setting
		managetype == 13 家园主人搬迁家园（交换）
			hid 是指定的家园ID
			param 是 另一个家园ID
		managetype == 14 家园留言
			hid 是指定的家园ID
			param 类型 0:日志 1:留言板
			ids 里面包含一个 seq 序号 0:新建, >0:修改已存在的留言
			syncdata 留言内容
		managetype == 15 清洁
			hid 是指定的家园ID param 是要清洁的点数
		managetype == 16 放置古董
			hid 是指定的家园ID param 是古董槽的位置, ids[0] 是古董在仓库的位置, 返回 ids[1] 是古董id
		managetype == 17 取下古董
			hid 是指定的家园ID param 是古董槽的位置
		managetype == 18 放置神器
			hid 是指定的家园ID param 是神器槽的位置, ids[0] 是神器在仓库的位置, 返回 ids[1] 是神器id
		managetype == 19 取下神器
			hid 是指定的家园ID param 是神器槽的位置
		managetype == 20 开始神器生产
			hid 是指定的家园ID param 是神器槽的位置, ids[0] 是使用配方的位置, 返回 ids[1] 是生产的物品id, 0 代表失败
		managetype == 21 停止神器生产
			hid 是指定的家园ID param 是生产槽的位置
		managetype == 22 收回产品
			hid 是指定的家园ID param 是生产槽的位置
		managetype == 23 转让家园
			hid 是指定的家园ID name 是要转让的目标角色名, syncdata 是仓库密码

*/

}

#endif

