#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=305,mod=998244353,INF=2e9;
#define rep(i,l,r)	for(int i=(l);i<=(r);i++)
#define atrep(i,l,r)	for(int i=(r);i>=(l);i--)
namespace subA{
	const int V=2005;
	int dp[N][V];
	int pre[N][V];
	int n,k;
	void pr(int now,int x){
		if(now==0||x==0){
			return ;
		}
		int sz=(now)*(now+1)/2;
		if(now==n)	sz--;
		int k=(x-pre[now][x])/sz;
		rep(i,1,k){
			cout<<1;
			rep(j,1,now)	cout<<0;
		}
		pr(now-1,pre[now][x]);
		
	}
	void solve(){
		cin>>n>>k;
		string str;
		cin>>str;
		str=" "+str;
		int all=n*(n+1)/2-1;
		if(all==k){
			rep(i,1,n){
				cout<<str[i];
			}
			cout<<endl;
		}else if(all>k){
			cout<<"Impossible"<<endl;
		}else{
			int minn=INF,pos=0;
			memset(dp,0x3f,sizeof dp);
			dp[0][0]=0;
			rep(i,1,n){
				int sz=(i)*(i+1)/2;
				if(i==n)	sz--;
				rep(V,1,k){
					dp[i][V]=min(dp[i-1][V],dp[i][V]);
					pre[i][V]=V;
					rep(d,1,V/sz){
						if(dp[i-1][V-sz*d]+d*(i+1)<dp[i][V]){
							dp[i][V]=min(dp[i-1][V-sz*d]+d*(i+1),dp[i][V]);
							pre[i][V]=V-sz*d;
						}
					}
					
				}	
			}
			int poss=0;
			rep(i,0,k*k){
				int xz=all+i*(n-1);
				if(xz>k){
					break;
				}
				
				int now=dp[n][k-xz]+i;
				if((k-xz)==0){
					now=i;
//					cout<<now<<" ";
				}
				if(now<minn){
					minn=now;
					poss=i;
					pos=k-xz;
				}
			}
			rep(i,1,n+poss)	cout<<0;
			pr(n,pos);
			cout<<endl;
		}
	}
}
namespace baoli{
	string str;
	int n,k;
	bool getans(string S){
		int sz=S.size();
		S=" "+S;
		int res=0;
		rep(l,1,sz){
			rep(r,l,sz){
				int len=min(r-l+1,n);
				int fl=0;
				for(int i=l,j=0;i-r+1<=len;i++,j++){
					if(S[i]<str[j]){
						res++;
						fl=1;
						break;
					}else if(S[i]>str[j]){
						fl=1;
						break;
					}
				}
				if(fl==0){
					if(r-l+1<n){
						res++;
					}
				}
				
			}
		}
		return (res==k);
	}
	void solve1(){
		cin>>n>>k;
		cin>>str;
		const int B=15;
		rep(len,n,B){
			rep(R,0,len){
				int L=len-n-R;
				if(L<0)	continue;
				if(L==0&&R==0){
					if(getans(str)){
						cout<<str<<endl;
						return;
					}
				}
				else if(L==0){
					rep(T,0,(1<<R)-1){
						string s1="",s2="";
						rep(i,1,R){
							char t=((T>>(i-1))&1)+'0';
							s2+=t;
						}
						string Tz=s1+str+s2;
						if(getans(Tz)){
							cout<<Tz<<endl;
							return;
						}
					}
				}
				else if(R==0){
					rep(S,0,(1<<L)-1){
						string s1="",s2="";
						rep(i,1,L){
							char s='0'+(S>>(i-1));
							s1+=s;
						}
						string Tz=s1+str+s2;
						if(getans(Tz)){
							cout<<Tz<<endl;
							return;
						}
					}
				}else{
					rep(S,0,(1<<L)-1){
						rep(T,0,(1<<R)-1){
							string s1="",s2="";
							rep(i,1,L){
								char s='0'+(S>>(i-1));
								s1+=s;
							}
							rep(i,1,R){
								char t=((T>>(i-1))&1)+'0';
								s2+=t;
							}
							string Tz=s1+str+s2;
							if(getans(Tz)){
								cout<<Tz<<endl;
								return;
							}
						}
					}
				}
			}
		}
		cout<<"Impossible"<<endl;
	}
}
main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	rep(i,1,T){
		if(c>=1&&c<=3)baoli::solve1();
		else subA::solve();
	}
}