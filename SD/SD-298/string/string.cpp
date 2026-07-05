#include<bits/stdc++.h>
using namespace std;
int id,t,n,k,pr[2005],siz[2005],dg[2431];
string s,sa,ss,an;
void dfs(int u,int m){
	if(u==m+1){
		bool subs=0;
		for(int i=0;i<=m-n;i++){
			bool can=1;
			for(int j=i;j<i+n;j++){
				if(s[j-i+1]!=ss[j]){
					can=0;break;
				}
			}if(can){
				subs=1;break;
			}
		}if(!subs)return;
		string tmp=" ";int cnt=0;
		
		for(int i=0;i<m;i++){
			for(int j=i;j<m;j++){
				tmp+=ss[j];
				if(tmp<s)cnt++;
			}tmp=" ";
		}
		if(cnt==k){
			an=ss;
		}
		return;
	}
	ss+='0';
	dfs(u+1,m);
	ss.back()='1';
	dfs(u+1,m);
	ss.pop_back();
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>id>>t;
	while(t--){
		memset(siz,0x3f,sizeof siz);
		siz[0]=0; 
		cin>>n>>k>>s;s=" "+s;sa=ss=an="";
		if(id<=2){
			for(int i=n;i<=15;i++){
				dfs(1,i);
				if(!an.empty()){
					break;
				}
			}if(!an.empty())cout<<an<<"\n";
			else cout<<"Impossible\n";
		}
		else if(id>=3&&id<=5){
			int tmp=0;
			for(int i=1;i<n;i++){
				tmp+=i;
				if(tmp>=k)break;
				for(int j=tmp;j<=k;j++){
					if(siz[j]>siz[j-tmp]+1){
						siz[j]=siz[j-tmp]+1;
						pr[j]=i;
					}
				}
			}int cnt=n*(n+1)/2-1;
			if(cnt>k){
				cout<<"Impossible\n";continue;
			}else if(cnt==k){
				cout<<s<<"\n";continue;
			}
			cnt=k-cnt;
			while(cnt>=0){
				int tg=cnt;
				sa=s;
				if(tg)sa+='1';
				while(tg){
					for(int i=1;i<=pr[tg];i++)sa+='0';
					tg-=pr[tg]*(pr[tg]+1)/2; 
					if(tg)sa+='1';
				}if(ss.size()==0||sa.size()<ss.size())ss=sa;
				cnt-=(n-1);
				s+='0';
			}
			for(int i=1;i<ss.size();i++)cout<<ss[i];cout<<"\n";
		}else cout<<"Impossible\n";
	}
	return 0;
}


