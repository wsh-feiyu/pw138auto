#ifndef __GNET_XMLCONFIGDB
#define __GNET_XMLCONFIGDB

#include <vector>
#include "xmldb.h"


namespace GNET
{


class XmlConfigDB : public XmlDB
{
	std::string version;
public:
	~XmlConfigDB() { }
	std::string GetFileName() const; 
	XmlObject WriteObject() const { return XmlObject("null"); }
	void LoadObject(const XmlObject &_obj);	
	std::string GetVersion() const { return version; }
};

};

#endif
