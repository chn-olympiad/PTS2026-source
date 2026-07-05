#include<bits/stdc++.h>
using namespace std;
const int N = 255;
int T,C,n,m,a[N],b[N],c[N];
bool hans;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		int xs = 0;
		for(int i = 1;i<=n;i++){
			scanf("%d",&a[i]);
			xs^=a[i]; 
		}
		for(int i = 1;i<=m;i++){
			scanf("%d",&b[i]);
			xs^=b[i];
		}
		if(xs){
//			cerr << xs << "?\n";
			puts("No");
			continue;
		}
		if(m==1){
			puts("Yes");
			for(int i = 1;i<n;i++)printf("1 ");
			puts("");
			continue;
		}
		hans = 0;
		int id = 0,l = 20,r = l+n-1,d = n-m;
		for(int p = 0,mp = 1<<d;p<mp;p++){
			l = 20;r = l+n-1;
			for(int i = 0;i<n;i++)c[l+i] = a[i+1];
			for(int i = 0;i<d;i++){
				if((p>>i)&1){
					c[l-1] = c[r]^c[r-1];
					r-=2;l--;
				}else{
					c[r+1] = c[l]^c[l+1];
					l+=2;r++;
				}
			}
			bool fg = 1;
			for(int i = 1;i<=m;i++){
				if(c[l+i-1]!=b[i]){
					fg = 0;
					break;
				}
			}
			if(fg){
				id = p;
				hans = 1;
				break;
			}
		}
		if(!hans)puts("No");
		else{
			puts("Yes");
			for(int i = 0;i<d;i++)
				printf("%d ",((id>>i)&1)+1);
			puts("");
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
