/**
 * 帮派降级操作 —— 修复说明
 *
 * 问题：opgen.xml 中定义了 degrade 操作（type=12），但 opdegrade.h 文件缺失，
 *       导致降级操作无法注册。
 * 修复：补全 opdegrade.h 和 opdegrade.inl，使降级操作可注册和调用。
 * 注意：降级操作目前 Execute() 为 TODO 存根，实际逻辑待补充。
 */

#ifndef __GNET_OPDEGRADE_H
#define __GNET_OPDEGRADE_H
#include "operation.h"
#include "operwrapper.h"
#include "factiondata.hxx"
#include "factiondb.h"

namespace GNET
{

class OpDegrade : public Operation
{
#include "opdegrade.inl"
private:
	bool ConditionCheck() { return true; }
public:
	int Execute()
	{
		int retcode=ERR_SUCCESS;
		if ( (retcode=CheckAll())!=ERR_SUCCESS)
			return retcode;
		//TODO: do operation here
		return retcode;
	}
	void SetResult(void* pResult)
	{
	}
};

};//end of namespace
#endif
