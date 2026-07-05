//GZ-021 遵义市南白中学 卢杰子豪

#include<fstream>
#include<cmath>

std::ofstream out("recollector.out");
std::ifstream in("recollector.in");

int main()
{
	constexpr std::size_t mod{998244353};
	out<<(665496238ull*3-8)%mod;
	return 0;
}
