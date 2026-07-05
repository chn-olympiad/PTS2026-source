#include<bits/stdc++.h>
//#define int long long
#define fi first
#define se second
#define pr pair<int,int>
#define vi vector<int>
#define pb push_back
#define ptn putchar('\n');
#define For(i,l,r) for(int i=l;i<=r;i++)
#define Rof(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=255,mod=998244353;int TT,TID,tcase;
int n,m,a[N],b[N];
void print(int a,int b){
	if(a+b==1)return;
	if(b>1){
		For(x,1,b/2)printf("2 ");
		a+=b/2;
		b%=2;
		return;
	}
	For(x,1,a/2)printf("1 ");
	b+=a/2;
	a%=2;
}
void Solve(){
	cin>>n>>m;
	For(i,1,n)scanf("%d",a+i);
	For(i,1,m)scanf("%d",b+i);
	if(m==1){
		int ss=0;
		For(i,1,n)ss^=a[i];
		if(ss==b[1]){
			printf("Yes\n");
			For(i,1,n-1)printf("1 ");ptn;
		}
		else printf("No\n");
		return;
	}
	
	
	
	
	For(i,1,n){
		int ss=a[i];
		for(int j=i+1;j<=n+1;ss^=a[j]^a[j+1]^a[j+2],j+=3){
			if(ss==b[1]){
				For(o,j,n+1){
					if((n-o+1)%3==0){
						if(o==n+1){
							
							
							
							
							
							
							
//	cout<<i<<endl;
	int nw=2,t=o-j+2,cc=a[1]^a[2],k;
	vi v;
	for(k=3;k<i;){
		if(cc==b[t]){
			v.pb(nw);
			nw=2;
			cc=a[k]^a[k+1];
			k+=2;t++;
		}
		else {
			cc^=a[k+1]^a[k+2]^a[k];
			nw+=3;
			k+=3;
		}
	}
	v.pb(nw);
	if(t==m&&cc==b[t]&&k==i){
		printf("Yes\n");
		print(0,j-i);
		for(int x:v)print(x,0);ptn;
		return;
	}
	
	
						}
						int t=o-j+2;
						vi v;
						int cc=0;
						For(k,o,n)cc^=a[k];cc^=a[1]^a[2];
						int k;
						int nw=2;
						for(k=3;k<i&&t<=m;){
							if(cc!=b[t]){
								cc^=a[k+1]^a[k+2]^a[k];
								k+=3;
								nw+=3;
							}
							else {
								cc=0;
								t++;
								v.pb(nw);nw=2;
								cc^=a[k+1]^a[k];
								k+=2;
							}
						}
						v.pb(nw);
						if(k==i&&t==m&&b[m]==cc){
							printf("Yes\n");
							reverse(v.begin(),v.end());
							print(v[0],n-o+1);
							For(i,1,(int)v.size()-1)print(v[i],0);
							print(j-i,0);
							ptn;return;
						}
					}
					else if((n-o+1)%3==1){
						int t=o-j+2;
						vi v;
						int cc=0;
						For(k,o,n)cc^=a[k];
						if(cc!=a[t])continue;
						if(i==1&&t==n){
							printf("Yes\n");
							print(0,n-o+1);ptn;
							return;
						}
						t++;
						int k;
						int nw=2;cc=a[1]^a[2];
						for(k=3;k<i&&t<=m;){
							if(cc!=b[t]){
								cc^=a[k+1]^a[k+2]^a[k];
								k+=3;
								nw+=3;
							}
							else {
								cc=0;
								t++;
								v.pb(nw);nw=2;
								cc^=a[k+1]^a[k];
								k+=2;
							}
						}
						v.pb(nw);
						if(k==i&&t==m&&b[m]==cc){
							printf("Yes\n");
							reverse(v.begin(),v.end());
							print(0,n-o+1);
							for(int x:v)print(x,0);
							print(j-i,0);
							ptn;return;
						}
					}
					if(o-j+2>m||a[o]!=b[o-j+2])break;
				}
			}
		}
	}
	Rof(i,n,1){
		int ss=a[i];
		for(int j=i-1;j>=0;ss^=a[j]^(j>0?a[j-1]:0)^(j>1?a[j-2]:0),j-=3){
//			cout<<ss<<endl;
			if(ss==b[m]){
				Rof(o,j,0){
					if(o%3==0){
						if(!o){
							
							
							
	int nw=2,t=m-(j-o)-1,cc=a[n-1]^a[n],k;
	vi v;
	for(k=n-2;k>i;){
		if(cc==b[t]){
			v.pb(nw);
			nw=2;
			cc=a[k]^a[k-1];
			k-=2;t++;
		}
		else {
			if(k>1)cc^=a[k-1]^a[k-2]^a[k];
			nw+=3;
			k-=3;
		}
	}
	v.pb(nw);
	if(t==1&&cc==b[t]&&k==i){
		printf("Yes\n");
		print(i-j,0);
		for(int x:v)print(0,x);ptn;
		return;
	}
							
						}
						int t=m-(j-o)-1;
						vi v;
						int cc=0;
						Rof(k,o,1)cc^=a[k];cc^=a[n]^a[n-1];
						int k;
						int nw=2;
						for(k=n-2;k>i&&t;){
							if(cc!=b[t]){
								if(k>1)cc^=a[k-1]^a[k-2]^a[k];
								k-=3;
								nw+=3;
							}
							else {
								cc=0;
								t--;
								v.pb(nw);nw=2;
								cc^=a[k-1]^a[k];
								k-=2;
							}
						}
						v.pb(nw);
						if(k==i&&t==1&&b[m]==cc){
							printf("Yes\n");
							reverse(v.begin(),v.end());
							print(o,v[0]);
							For(i,1,(int)v.size()-1)print(0,v[i]);
							print(0,i-j);
							ptn;return;
						}
					}
					else if(o%3==1){
						int t=m-(j-o)-1;
						vi v;
						int cc=0;
						For(k,o,n)cc^=a[k];
						if(cc!=a[t])continue;
						if(i==1&&t==1){
							printf("Yes\n");
							print(o,0);ptn;
							return;
						}
						t--;
						int k;
						int nw=2;
						for(k=n-2;k>i&&t;){
							if(cc!=b[t]){
								if(k>1)cc^=a[k-1]^a[k-2]^a[k];
								k-=3;
								nw+=3;
							}
							else {
								cc=0;
								t--;
								v.pb(nw);nw=2;
								cc^=a[k-1]^a[k];
								k-=2;
							}
						}
						v.pb(nw);
						if(k==i&&t==1&&b[m]==cc){
							printf("Yes\n");
							reverse(v.begin(),v.end());
							print(o,v[0]);
							For(i,1,(int)v.size()-1)print(0,v[i]);
							print(0,i-j);
							ptn;return;
						}
					}
					if(m-(j-o)-1<1||a[o]!=b[m-(j-o)-1])break;
				}
			}
		}
	}
	int nw=2,t=1,cc=a[1]^a[2],i;
	vi v;
	for(i=3;i<=n;){
		if(cc==b[t]){
			v.pb(nw);
			nw=2;
			cc=a[i]^a[i+1];
			i+=2;t++;
		}
		else {
			cc^=a[i+1]^a[i+2]^a[i];
			nw+=3;
			i+=3;
		}
	}
	v.pb(nw);
	if(t==m&&cc==b[t]&&i==n+1){
		printf("Yes\n");
		for(int x:v)print(x,0);
		ptn;
	}
	printf("No\n");
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>TID>>TT;
	for(tcase=1;tcase<=TT;tcase++)Solve();
	return 0;
}
