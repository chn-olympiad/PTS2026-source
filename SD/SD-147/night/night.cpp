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
const int N = 255;
int a[N],b[N];
deque<int> q;
void solve(){
	int n = read(), m = read();
    a[0]=b[0]=0;
	FOR(i,1,n)a[i]=read(),a[0]^=a[i];
	FOR(i,1,m)b[i]=read(),b[0]^=b[i];
	if(a[0]!=b[0]){
		cout<<"No\n";
		return;
	}
	if(n-m<=16){
		int up = 1<<n-m;
		FOR(s,0,up-1){
			q.clear();
			FOR(i,1,n)q.push_back(a[i]);
			FOR(j,1,n-m){
				if(s&(1<<j-1)){
					int res=q.back();q.pop_back();
					res^=q.back();q.pop_back();
					q.push_front(res); 
				}else{
					int res=q.front();q.pop_front();
					res ^= q.front();q.pop_front();
					q.push_back(res);
				}
			}	
			bool fg=1; 
			FOR(i,0,m-1){
				fg&=q[i]==b[i+1];
			}	
			if(fg){
				cout<<"Yes\n";
				FOR(i,0,n-m-1){
					if(s&(1<<i))cout<<"2 ";
					else cout<<"1 ";
				}
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
		return;
	}
	if(m==1){
		int res=0;
		FOR(i,1,n)res^=a[i];
		if(res==b[1]){
			cout<<"Yes\n";
			FOR(i,2,n){
				cout<<"1 ";
			}
			cout<<"\n";
		}else cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	FOR(i,1,n-m)cout<<"1 ";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--)solve();
    return 0;
}

// g++ night.cpp -o night -std=c++14 -O2 -Wall

