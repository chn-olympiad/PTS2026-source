//string 7 3 2048
#include<bits/stdc++.h>
using namespace std;

const int N=205;
const int K=3005;

bool fl;
string s;
int sid,T,n,k;
int a[N],b[N];

inline bool check(int len){
	int s=0;
	bool vf=0;
	for(int i=1;i<=len;++i){
		int now=1;
		for(int j=i;j<=len;++j){
			if(a[j]==b[now]){
				now++;
				if(now>n){
					vf=1;
					break;
				}
				s++;
			}else if(a[j]<b[now]){
				s+=(len-j+1);
				break;
			}else{
				break;
			}
		}
	}
	if(vf&&s==k) return 1;
	return 0;
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>sid>>T;
	while(T--){
		cin>>n>>k>>s;
		if(n==1&&s[0]=='0'){
			cout<<"Impossible\n";
			continue;
		}
		for(int i=1;i<=n;++i){
			b[i]=s[i-1]-'0';
		}
		if(sid<=3){
			fl=0;
			for(int len=n;len<=15;++len){
				for(int i=0;i<(1<<len);++i){
					for(int j=0;j<len;++j) a[j+1]=(i>>j)&1;
					if(check(len)){
						fl=1;
						for(int j=1;j<=len;++j) cout<<a[j];
						cout<<"\n";
						break;
					}
				}
				if(fl) break;
			}
			if(!fl) cout<<"Impossible\n";
		}else if(sid<=6){
			k-=((n+1)*n/2-1);
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=n;++i) cout<<"0"; 
			int now=n-1;
			while(k){
				if(k>=now){
					k-=now;
					cout<<"0";
				}else{
					cout<<"1";
					now=0;
				}
				now=min(n-1,now+1);
			}
			cout<<"\n";
		}else{
			cout<<"Impossible\n";	
		}
	}
	return 0;
}
