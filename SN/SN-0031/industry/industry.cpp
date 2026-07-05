//SN-0031 何昊雨铮 西安铁一中国际合作学校
#include<bits/stdc++.h>
using namespace std;
#define int long long
inline int read()
{
	char cc;
	while(1){cc=getchar();if(('0'<=cc&&cc<='9')||cc=='-')break;}
	int sum=0,flag=1;
	cc=='-'?flag=-1:sum=cc^48;
	while(1){cc=getchar();if(cc<'0'||'9'<cc)break;sum=(sum<<1)+(sum<<3)+(cc^48);}
	return sum*flag;
}
inline void print(int x)
{
	if(!x)putchar('0');
	if(x<0){putchar('-');x=-x;}
	int numm[25],cntt=0;
	while(x){numm[++cntt]=x%10;x/=10;}
	for(int i=cntt;i>=1;i--)putchar(numm[i]+'0');
	putchar(' ');
}
signed main()
{
//	freopen("industry.in","r",stdin);
//	freopen("industry.out","w",stdout);

	return 0;
}

