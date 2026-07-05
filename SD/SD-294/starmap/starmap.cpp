#include<bits/stdc++.h>
//#define LOCAL 
using namespace std;
int rd()
{
	int s=0,g=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')g=-1;c=getchar();}
	while(isdigit(c)){s=(s<<3)+(s<<1)+(c-'0');c=getchar();}
	return s*g;
}
void wt(int x)
{
	if(x<0){x=-x;putchar('-');}
	if(x>9){wt(x/10);}
	putchar(x%10+'0');
	return ;
}
int main()
{
	#ifdef LOCAL
		freopen("starmap.in","r",stdin);
		freopen("starmap.out","w",stdout);
	#endif
	#ifdef LOCAL
		fclose(stdin);
		fclose(stdout);
	#endif
	return 0;
} 
