#include<bits/stdc++.h>
#define FOR(i,l,r) for(int i = l; i<=r; i++)
#define ROF(i,r,l) for(int i = r; i>=l; i--)
#define cmin(x,y) x=min(x,y)
#define cmax(x,y) x=max(x,y)
#define all(x) (x).begin(),(x).end()
using namespace std;
inline int read(){
    int x=0,f=1;
    char c=getchar();
    while(!isdigit(c)){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(isdigit(c)){
        x=x*10+c-48;
        c=getchar();
    }
    return x*f;
}
inline void write(int x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x>9)write(x/10);
    putchar(x%10+48);
}
const int N = 205,inf=0x3f3f3f3f,NN=3000;
int cid;
string s,t;
namespace Trie{
	int ch[N*N][2], tag[N*N],sz[N*N],tot;
	void insert(string s){
		FOR(i,0,tot){
			ch[i][0]=ch[i][1]=tag[i]=sz[i]=0;
		}
		tot = 0;
		for(int i = 0; i<s.size(); i++){
			int p = 0;
			for(int j = i; j<s.size(); j++){
				int c=s[j]-'0';
				if(ch[p][c])p=ch[p][c];
				else p = ch[p][c]=++tot;
				sz[p]++;tag[p]++;
			}
		} 
	}
	void dfs(int x){
		if(ch[x][0]){
			dfs(ch[x][0]);
			sz[x]+=sz[ch[x][0]]; 
		} 
		if(ch[x][1]){
			dfs(ch[x][1]);
			sz[x]+=sz[ch[x][1]];
		}
	}
	int calc(string s){
		int sum=0,p=0;
		for(int i = 0; i<s.size(); i++){
			int c=s[i]-'0';
			if(c==1&&ch[p][0])sum+=sz[ch[p][0]];
			sum += tag[p];
			p=ch[p][c];
			if(!p)return -1;
		}
		return sum;
	}
}
int dp[NN]; 
void solve(){
	int n = read(), k = read();
	cin>>s;
	if(cid<=3){
		FOR(len,1,15){
			int up = 1<<len;
			FOR(i,0,up-1){
				t="";
				FOR(j,0,len-1)t+=(i&(1<<j))?"1":"0";
				Trie::insert(t);
				Trie::dfs(0);
				int res=Trie::calc(s);
				if(res==k){
					cout<<t<<"\n";
					return;
				} 
			}
		}
		cout<<"Impossible\n";
		return;
	} 
	bool fg=1;
	FOR(i,0,n-1)fg &= s[i]=='0'; 
	if(fg){
		int t = n-1,sum=(t+1)*t/2+t;
		auto calc = [&](int len){
			if(len<=t)return (len+1)*len/2;
			return (t+1)*t/2+(len-t)*t; 
		};
		if(sum<=k){
			memset(dp,0x3f,sizeof dp);
			dp[0]=-1;
			FOR(i,n,k){
				if(calc(i)<=k)dp[calc(i)]=i;
				else break;
			}
			FOR(i,1,k){
				if(dp[i]==inf)continue;
				FOR(j,1,k){
					if(i+calc(j)<=k)cmin(dp[i+calc(j)],dp[i]+j+1);
					else break;
				}
			}
			int p = k;
			if(dp[p]==inf){
				cout<<"Impossible\n";
				return;
			}
			while(p){
				FOR(j,1,p){
					if(dp[p]==dp[p-calc(j)]+j+1){
						if(p<k)cout<<"1";
						FOR(k,1,j)cout<<"0";
						p-=calc(j);
						break;
					}
				}
			}
			cout<<"\n";
		}else cout<<"Impossible\n";
		return;
	}
	cout<<s<<"\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cid=read();
	int t=read();
    while(t--)solve();
    return 0;
}

// g++ X.cpp -o X -std=c++14 -O2 -Wall

