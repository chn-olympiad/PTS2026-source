#include<bits/stdc++.h>
#define ll long long
#define N 300

using namespace std;
ll read(){
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
ll c,t,n,m,ans,flag;
ll a[N],b[N];
deque<ll>q;

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),t=read();
	while(t--){
		n=read(),m=read(),ans=0;
		if(m==1){
			ll res=0;
			for(int i=1;i<=n;i++)res^=read();
			for(int i=1;i<=m;i++)b[i]=read();
			if(res==b[1]){
				for(int i=1;i<=n-1;i++)cout<<1<<" ";
				cout<<"\n";
			}
		}else{
			for(int i=1;i<=n;i++)q.push_back(a[i]=read());
			for(int i=1;i<=m;i++)b[i]=read();
			if(n==m){
				for(int i=1;i<=n;i++){
					if(a[i]!=b[i]){
						flag=1;	
						break;	
					}
				}
				if(!flag)cout<<"Yes\n\n";
				else cout<<"No\n";
			}
			else{
				for(int i=0;i<(1<<(n-m));i++){
					flag=0;
					for(int j=0;j<n-m;j++){
						if(i&(1<<j)){
							ll fir=q.back();q.pop_back();
							ll sec=q.back();q.pop_back();
							q.push_front(fir^sec);				
						}else{
							ll fir=q.front();q.pop_front();
							ll sec=q.front();q.pop_front();
							q.push_back(fir^sec);
						}
					}
					ll cnt=0;
					while(!q.empty()){if(b[++cnt]!=q.front())flag=1;q.pop_front();}
					if(!flag){
						ans=i;
						break;
					}for(int j=1;j<=n;j++)q.push_back(a[j]);
				}
				if(!flag){
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++){
						if(ans&(1<<(i-1)))cout<<2<<" ";
						else cout<<1<<" ";
					}
					cout<<"\n";
				}else cout<<"No\n";
			}
		}
	}
	return 0;
}

