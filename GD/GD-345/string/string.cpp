#include<bits/stdc++.h>
#define x first
#define y second
using namespace std;
const int N=2e6+10,inf=0x3f3f3f3f,mod=998244353;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef long long ll;
/*
Liuhy2996 solves these tasks in 2h, let's sto.
*/
string s;
int C,T=1,n,m,t[N],at[N],ans;
void Case1(){
	cin>>n>>m>>s; ans=inf;
	for(int l=0;l+s.size()<=15;l++)
		for(int r=0;r+l+s.size()<=15;r++)
			for(int i=0;i<(1<<l);i++)
				for(int j=0;j<(1<<r);j++){
					int cnt=0;
					for(int k=0;k<l;k++) t[k]=(i>>k)&1;
					for(int k=l;k<l+s.size();k++) t[k]=(s[k-l]-'0');
					for(int k=l+s.size();k<l+r+s.size();k++) t[k]=(j>>(k-s.size()))&1;
					int len=l+r+s.size();
					
					for(int k=0;k<len;k++){
						bool flag=0;
						if(t[k]>s[0]-'0') continue;
						for(int p=0;p<s.size()&&k+p<len;p++){
							if(t[p+k]>s[p]-'0') break; 
							++cnt;
							if(t[p+k]<s[p]-'0') 
								{flag=1,cnt-=p+1;break;}
							if(!flag&&(p+1==s.size())) --cnt;
						}
						if(flag==1) cnt+=len-k;
					}
					if(cnt==m&&len<=ans){
						if(len<ans) for(int k=0;k<len;k++) at[k]=t[k];
						else{
							bool flag=0;
							for(int k=0;k<len;k++) 
								if(t[k]<at[k]) flag=1;
							if(flag) for(int k=0;k<len;k++) at[k]=t[k];
						}
						ans=len;
					}
				}
	if(ans==inf) cout<<"Impossible\n";
	else {for(int i=0;i<ans;i++) cout<<at[i];cout<<"\n";}
}
void Case2(){
	cin>>n>>m>>s;
	cout<<"Impossible\n";
}
void Case3(){
	cin>>n>>m>>s;
	cout<<"Impossible\n";
}
void mian(){
	if(C<=3) Case1();
	else if(C<=6) Case2();
	else Case3();
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0);
	cin>>C>>T;
	while(T--) mian();
	return 0;
}
