#ifndef __GNET_DEBUGITEM_HPP
#define __GNET_DEBUGITEM_HPP

#include <string>
#include <vector>
#include "octets.h"

namespace GNET
{

struct CodeLine
{
	unsigned short addr;
	Octets data;
};

struct CodeJmp
{
	unsigned short from;
	unsigned short to;
	unsigned char type;
};

struct CodeReloc
{
	unsigned short id;
	unsigned short line;
	unsigned short offset;
};

struct Skeleton
{
	unsigned short id;
	unsigned short size;
	unsigned short codesize;
	unsigned short maxsize;

	unsigned short retline;
	unsigned short resline;
	unsigned short resoffset;
	unsigned short sessionline;
	unsigned short sessionoffset;

	std::vector<CodeLine> lines;
	std::vector<CodeJmp> jmps;
	std::vector<CodeReloc> relocs;

	Skeleton() : id(0), size(0), codesize(0), maxsize(0), retline(0), resline(0), sessionline(0) { }
	void Clear() { size = 0; id = 0; codesize = 0; maxsize= 0; lines.clear(); jmps.clear(); relocs.clear(); }
	bool Empty() const { return size == 0; }
	bool NeedInit() const { return !lines.empty(); }
	void Init(const Octets &data);
};

struct DebugItem
{
	int m_iID;
	int m_iCodeID;
	int m_iRes;
	int m_iResPos;
	int m_iRetPos;
	int m_iCheckSessionPos;

	time_t m_tStart;
	time_t m_tEnd;

	std::string m_precodeName;
	std::string m_param;

	Skeleton m_skeleton;

	DebugItem() : m_iID(0), m_iCodeID(0), m_iRes(0), 
		m_iResPos(0), m_iRetPos(0), m_iCheckSessionPos(0), m_tStart(0), m_tEnd(0) { }

	bool NeedPatchRes() const { return m_iResPos != 0; }
	bool NeedPatchRet() const { return m_iRetPos != 0; }
	bool NeedPatchSession() const { return m_iCheckSessionPos != 0; }
	bool TimeValid() const;
	bool HasSkeleton() const { return ! m_skeleton.Empty(); }

	std::string GetParam() const { return m_param; }

	bool IsEmpty() const { return m_iID == 0; }
	void Clear() { m_iID = 0; m_skeleton.Clear(); }

};

};

#endif
