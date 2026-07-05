#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5;
int n,m,a[N],b[N],c[N];
int main(){
//	system("fc recollector3.out recollector3.ans");
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int Cc,T;scanf("%d%d",&Cc,&T);
//	cout<<Cc<<' '<<T<<'\n';
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		bool Fl=0;
		for(int s=0;s<(1<<(n-m));s++){
			for(int i=0;i<=10*m;i++) c[i]=0;
			for(int i=1;i<=n;i++) c[i+2*m]=a[i];
			int l=2*m+1,r=l+n-1;
			for(int i=0;i<n-m;i++){
				if(s&(1<<i)){
					c[--l]=c[r]^c[r-1];
					r-=2;
				}else{
					c[++r]=c[l]^c[l+1];
					l+=2;
				}
			}
			bool fl=1;
//			cerr<<l<<' '<<r<<'\n';
			for(int i=l;i<=r;i++){
//				cerr<<c[i]<<' '<<b[i-l+1]<<'\n';
				if(c[i]!=b[i-l+1]) fl=0;
			}
			if(fl){
				printf("Yes\n");
				for(int i=0;i<n-m;i++){
					if(s&(1<<i)) cout<<"2 ";
					else cout<<"1 ";
				}
				cout<<'\n';
				Fl=1;
				break;
			}
		}
		if(!Fl) printf("No\n");
	}
}
//10min
//40min
//100min 64pts
//101min 100pts
/*
0 2
8 100
01000100
*/
