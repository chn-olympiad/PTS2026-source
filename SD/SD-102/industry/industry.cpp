#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int qread(){
	#define qr qread()
	int x=0,c=getchar(),t=1;
	while(c<'0'||c>'9'){
		t^=(c=='-');
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return (t?x:-x);
}
inline void qwrite(int x){
	#define qw(_) qwrite(_)
	#define qws(_) qw(_),putchar(' ')
	#define qwe(_) qw(_),putchar('\n')
	if(x<0) putchar('-'),x=-x;
	if(x>9) qw(x/10);
	putchar(x%10+'0');
	return;
}
signed main(){
//	freopen("industry.in","r",stdin);
//	freopen("industry.out","w",stdout);
	return 0;
}
//第一次也可能是最后一次参加省选捏，唉。 
//时间过的好快，好像23年暑假集训还在不久前，是我短暂oi生涯中最快乐最充实的一次集训 。 
//这几年真的认识了很多人交了很多朋友，无论是在学oi还是whk 时，
//当然其中不乏有些变得几乎不再联系，有的是因为考去了不同的学校，有的可能只是单纯因为没时间， 
//高中whk压力真的变大不少，留给自己发呆的时间越来越少了，但至少日子过得还算充实 。
//过不了多久就要正式退役回归whk了，希望未来能考上个理想的大学吧，再见，oi。 
