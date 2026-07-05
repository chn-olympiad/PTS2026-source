//GZ-015 遵义市第四中学 蒋晨阳
#include <bits/stdc++.h>
using i8 = signed char;
using u8 = unsigned char;
using i16 = short;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;
#ifdef _DEBUG
#define DBG(...)	__VA_ARGS__
template <class T>
void dbgImpl(const char*name, T&&t) {
	std::cerr << name << '\t' << t << '\n';
}
template <class T, class... Args>
void dbgImpl(const char*names, T&&t, Args...&&args) {
	const char*comma = strchr(names, ',');
	if (comma) {
		std::string name(names, comma - names);
		std::cerr << name << '\t' << t << '\n';
		dbgImpl(comma + 1, args...);
	} else std::cerr << names << '\t' << t << '\n';
}
#else
#define DBG(...)	(void)0
void dbgImpl(...) {}
#endif
#define DBG_IMPL(...)	(\
	std::cerr << "# line" __LINE__ ":\n",	\
	dbgImpl(#__VA_ARGS__, ##__VA_ARGS__),	\
	std::cerr << '\n')
int main() {
	while (1);
}
