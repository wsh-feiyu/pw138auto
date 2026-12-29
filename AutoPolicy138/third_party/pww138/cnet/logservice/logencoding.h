#ifndef __GNET_LOGENCODING_H
#define __GNET_LOGENCODING_H

#include <errno.h>
#include <iconv.h>
#include <string>

namespace GNET
{
namespace LogEncoding
{

inline bool IsUtf8(const std::string& text)
{
	const unsigned char* data = reinterpret_cast<const unsigned char*>(text.data());
	for (size_t i = 0; i < text.size();)
	{
		unsigned char lead = data[i++];
		if (lead < 0x80) continue;
		size_t count;
		unsigned char low = 0x80, high = 0xbf;
		if (lead >= 0xc2 && lead <= 0xdf) count = 1;
		else if (lead >= 0xe0 && lead <= 0xef)
		{
			count = 2;
			if (lead == 0xe0) low = 0xa0;
			if (lead == 0xed) high = 0x9f;
		}
		else if (lead >= 0xf0 && lead <= 0xf4)
		{
			count = 3;
			if (lead == 0xf0) low = 0x90;
			if (lead == 0xf4) high = 0x8f;
		}
		else return false;
		if (text.size() - i < count || data[i] < low || data[i] > high) return false;
		++i;
		while (--count)
		{
			if (data[i] < 0x80 || data[i] > 0xbf) return false;
			++i;
		}
	}
	return true;
}

// Legacy daemons emit GBK; newer sources already emit UTF-8. The protocol
// carries no charset tag, so prefer strict UTF-8 and otherwise decode GBK.
inline std::string ToUtf8(const std::string& text)
{
	if (IsUtf8(text)) return text;
	iconv_t converter = iconv_open("UTF-8", "GBK");
	std::string result;
	result.reserve(text.size());
	char* input = const_cast<char*>(text.data());
	size_t remaining = text.size();
	while (remaining)
	{
		if (converter != (iconv_t)-1)
		{
			char buffer[1024];
			char* output = buffer;
			size_t available = sizeof(buffer);
			size_t status = iconv(converter, &input, &remaining, &output, &available);
			int conversion_error = errno;
			result.append(buffer, sizeof(buffer) - available);
			if (status != (size_t)-1) break;
			if (conversion_error == E2BIG) continue;
		}
		// Preserve ASCII and replace undecodable/truncated legacy bytes with U+FFFD.
		if (static_cast<unsigned char>(*input) < 0x80) result += *input;
		else result += "\xef\xbf\xbd";
		++input;
		--remaining;
	}
	if (converter != (iconv_t)-1) iconv_close(converter);
	return result;
}

}
}

#endif
