#include<bits/stdc++.h>

using namespace std;
typedef pair<int,int> pii;
const int N=1e6+5,INF=1e18;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')  f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int n,m,ans,cnt,k;
/*
我们要在s的基础上加0/1去构造t
不好写
我们直接去枚举t 检验子串 KMP
错误点在于不是最短 
15pts得到
考虑性质B 
*/
int s[105],t[105];
void sol(){
	n=read(),k=read();
	for(int i=1;i<=n;i++){
		char ch;
		cin>>ch;
		s[i]=ch-'0';
	}
	for(int len=n;len<=15;len++){
		int w=(1<<len);
		for(int ss=0;ss<w;ss++){
			for(int i=0;i<len;i++){
				if((ss>>i)&1) t[i+1]=1;
				else t[i+1]=0;
			}
			bool ff=0;
			for(int i=1;i<=len;i++){
				if(i+n-1>len)  break;
				bool f=1;
				for(int j=1;j<=n;j++){
					if(s[j]!=t[i+j-1]){
						f=0;
						break;
					}
				}
				if(f)  ff=1;
			}
			if(!ff)  continue;
			cnt=0;
			for(int l=1;l<=len;l++){
				bool qaq=0;
				for(int ll=0;l+ll<=len;ll++){
					if(t[l+ll]==1&&s[ll+1]==0){
						break;
					}
					if(t[l+ll]==s[ll+1]){
						if(ll+1<n)  cnt++;
						continue;
					}  
					qaq=1;
					cnt+=len-l-ll+1;
					break;
				}
			}
			if(cnt==k){
				for(int i=1;i<=len;i++){
					cout<<t[i];
				}
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    int C=read(),T=read();
    while(T--){
    	   sol();
	} 
	return 0;
}

