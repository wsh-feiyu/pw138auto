#ifndef __GNET_REPORTINFO_HPP
#define __GNET_REPORTINFO_HPP

#include <vector>
#include <string>
#include <map>
#include <set>
#include "marshal.h"
#include "thread.h"
#include "acconstants.h"

namespace GNET
{

struct ThreadTime
{
	int tid;
	int all_secs;
	int kernel_secs;
	int user_secs;

	ThreadTime() : tid(0), all_secs(0), kernel_secs(0), user_secs(0) { }
	ThreadTime(int _tid, int _all_secs, int _kernel_secs, int _user_secs )
		: tid(_tid), all_secs(_all_secs), kernel_secs(_kernel_secs), user_secs(_user_secs) { }
};

struct ProtoStat
{
	int gamedatasend;
	short keepalive;
	short acreport;

	ProtoStat() : gamedatasend(0), keepalive(0), acreport(0) { }
	ProtoStat(int _gamedatasend, short _keepalive, short _acreport )
		: gamedatasend(_gamedatasend), keepalive(_keepalive), acreport(_acreport) { }
	bool operator==(const ProtoStat &ps) const { return this == &ps ||
		gamedatasend == ps.gamedatasend && keepalive == ps.keepalive && acreport == ps.acreport; }
};

struct MemInfo
{
    unsigned int ct;
    MemInfo() : ct(0) { }
    void Clear() { ct = 0; }
    bool IsEmpty() const { return ct == 0; }
	bool operator==(const MemInfo &info) const { return this == &info ||
		ct == info.ct; }
	bool operator<(const MemInfo &info) const { if( this == &info ) return false;
		return ct < info.ct; }
	void SetCT(unsigned int _ct)
	{
		ct = _ct/(64*1024*1024);
	}
};

struct CPUInfo
{
	unsigned short arch;
	unsigned short level;
    unsigned int ct;
    CPUInfo() : ct(0) { }
    void Clear() { ct = 0; }
    bool IsEmpty() const { return ct == 0; }
	bool operator==(const CPUInfo &info) const { return this == &info ||
		arch == info.arch && level == info.level && ct == info.ct; }
	bool operator<(const CPUInfo &info) const { if( this == &info ) return false;
		if( arch < info.arch ) return true;
		if( arch == info.arch && level < info.level ) return true;
		if( arch == info.arch && level == info.level && ct < info.ct ) return true;
		return false; }
	void SetCT(unsigned int _ct)
    {
        ct = _ct/(50*1000*1000);
    }
};

struct Platform
{
    unsigned int id;
    unsigned int majorversion;
    unsigned int minorversion;
    unsigned int buildnumber;
    unsigned int mem_size;
    unsigned short cpu_arc;
    unsigned short cpu_lvl;
    unsigned int cpu_ct;
	std::string adp_des;
    Platform() : id(0) { }
    void Clear() { id = 0; }
    bool IsEmpty() const { return id == 0; }
	bool operator==(const Platform &pl) const { return this == &pl ||
		id == pl.id && majorversion == pl.majorversion && minorversion == pl.minorversion
		&& buildnumber == pl.buildnumber; }
	bool operator<(const Platform &pl) const { if( this == &pl ) return false;
		if( id < pl.id ) return true;
		if( id == pl.id && majorversion < pl.majorversion ) return true;
		if( id == pl.id && majorversion == pl.majorversion && minorversion < pl.minorversion ) return true;
		if( id == pl.id && majorversion == pl.majorversion && minorversion == pl.minorversion 
			&& buildnumber < pl.buildnumber ) return true;
		return false; }
};

struct AdapterInfo
{
	std::string des;
    void Clear() { des.clear(); }
    bool IsEmpty() const { return des.empty(); }
	bool operator==(const AdapterInfo &info) const { return this == &info ||
		des == info.des; }
	bool operator<(const AdapterInfo &info) const { if( this == &info ) return false;
		return des < info.des; }
	void SetDes(const std::string &str);
};

struct StackPattern
{
	unsigned int m_uCaller;
	unsigned int m_uSize;
	unsigned int m_uPattern;

    StackPattern() : m_uSize(0) { }
	StackPattern(unsigned int uCaller, unsigned int uSize, unsigned int uPattern)
		: m_uCaller(uCaller), m_uSize(uSize), m_uPattern(uPattern) { }
	StackPattern(unsigned int uPattern) : m_uCaller(0), m_uSize(1), m_uPattern(uPattern) { }
    void Clear() { m_uSize = 0; }
    bool IsEmpty() const { return m_uSize == 0; }

	bool operator<(const StackPattern &sp) const { if( this == &sp ) return false;
		if( m_uCaller < sp.m_uCaller ) return true;
		if( m_uCaller == sp.m_uCaller && m_uSize < sp.m_uSize ) return true;
		if( m_uCaller == sp.m_uCaller && m_uSize == sp.m_uSize && m_uPattern < sp.m_uPattern ) 
			return true;
		return false; 
	}
};

typedef std::map<StackPattern, unsigned long long> PatternMap;

struct Mouse
{
    enum { RegionCount = 9 };
    unsigned int     lbuttondownfreq;
    unsigned int     rbuttondownfreq;
    unsigned int     mousemovefreq;
    float  mousemovevelo;
    unsigned int  g_counts[RegionCount];
    unsigned int  g_times[RegionCount];

	int GetAllCounts() const
	{
		int r = 0;
		for(unsigned int i = 0; i < RegionCount; ++i)
			r += g_counts[i];
		return r;
	}
};

class UserSessionData;

struct ReportInfo
{
	enum InfoTypes { 
		INFO_NULL = 0,
		INFO_STACK = 1,					
		INFO_STACKBRIEF = 2,			
		INFO_MOUSE = 3,  				// TODO
		INFO_MEMORY = 4,				
		INFO_PROCESSTIMES = 5,			// TODO 
		INFO_MODULES = 6,				// 
		INFO_THREADSTIMES = 7,			// TODO
		INFO_PROCESSLIST = 8, 			// 
		INFO_WINDOWLIST = 9, 			// 
		INFO_APILOADER = 10,            // for reqeust, return immediately
		INFO_PLATFORMVERSION = 11,		// 
		INFO_SPY	= 12,
	};

	char m_cInfoType;
	int m_iUserID;

	ReportInfo() : m_cInfoType(INFO_NULL), m_iUserID(0) { }
	virtual ~ReportInfo() { }

	virtual void Decode(Marshal::OctetsStream &os) { };
	void operator() (UserSessionData *data);
	virtual void VisitData(UserSessionData *data);
	static void DeliverReport(int iUserID, Octets &oss);
	//static void Uncompress( Octets & os_com, Octets & os_src );
};

struct StackPatternInfo : public ReportInfo
{
	PatternMap pattern_map;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

/*

struct StackBriefInfo : public ReportInfo
{
	MapIUI patterns;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
	int brief(int caller, int pattern, size_t size );
	static Thread::Mutex locker;
	typedef std::map<int, std::pair<int, std::pair<size_t, int> > > BriefMap;
	static BriefMap map;
	static BriefMap GetBrief() { return map; }
};

*/

struct PlatformInfo : public ReportInfo
{
	Platform platform;
	CPUInfo cpuinfo;
	MemInfo meminfo;
	AdapterInfo adapterinfo;
	std::vector<Octets> hardinfos;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct MouseInfo : public ReportInfo
{
	Mouse mouse;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct MemoryInfo : public ReportInfo
{
	void Decode(Marshal::OctetsStream &os) { }
};

struct APIResInfo : public ReportInfo
{
	std::vector<std::pair<short, int> > apiRes;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct ProcessTimesInfo : public ReportInfo
{
	ThreadTime process_time;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct ThreadTimesInfo : public ReportInfo
{
	std::vector<ThreadTime> thread_times;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct StringInfo : public ReportInfo
{
	std::vector<std::string> more;
	std::vector<std::string> less;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct ModuleInfo : public ReportInfo
{
	std::vector<std::pair<std::string, int> > more;
	std::vector<std::pair<std::string, int> > less;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

struct SpyInfo : public ReportInfo
{
	Octets spydata;
	void Decode(Marshal::OctetsStream &os);
	void VisitData(UserSessionData *data);
};

	

};

#endif
