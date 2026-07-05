#include <bits/stdc++.h>
using namespace std;
int read(int &x){
	x=0;
	static int f=0;
	char c=getchar();
	while (c<'0'||c>'9'){
		if (c=='-') f=1;
		c=getchar();
	}
	while (c>='0'&&c<='9') x=(x<<3)+(x<<1)+(int)c-48,c=getchar();
	if (f) x=-x;
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	return 0;
}
