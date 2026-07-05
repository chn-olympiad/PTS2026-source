#include "bits/stdc++.h"
using namespace std;
int n,k,l,flag;
int f[2005],pre[2005],pre2[2005],ans[2005];
string s;
void dg(int x,string now){
	if(flag) return;
	if(x>l){
		if((int)now.find(s)==-1) return;
		int cnt=0;
		for(int i=0;i<l;i++)
			for(int j=i;j<l;j++){
				string str="";
				for(int k=i;k<=j;k++) str+=now[k];
				cnt+=str<s;
			}
		if(cnt!=k) return;
		cout<<now<<'\n';
		return void(flag=1); 
	}
	dg(x+1,now+'0');
	if(flag) return;
	dg(x+1,now+'1');
}
int main(void){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		flag=0;
		cin>>n>>k>>s;
		if(c<=3){
			for(l=1;l<=15;l++){
				flag=0;
				dg(1,"");
				if(flag) break;
			}
			if(!flag) cout<<"Impossible\n";
		}else if(c<=6){
			memset(f,127/3,sizeof f);
			memset(pre,0,sizeof pre);
			memset(pre2,0,sizeof pre2);
			f[0]=0;
			for(int i=1;i<=k;i++)
				for(int j=1;;j++){
					int sum=0;
					for(int t=1;t<n;t++) sum+=max(j-t+1,0);
					if(sum>i) break;
					if(f[i]>f[i-sum]+j+1){
						f[i]=f[i-sum]+j+1;
						pre[i]=sum;
						pre2[i]=j;
					}
				}
			int cnt=0;
			for(int i=k;i;i-=pre[i]){
				for(int j=1;j<=pre2[i];j++) ans[++cnt]=0;
				if(i!=pre[i]) ans[++cnt]=1;
			}
			reverse(ans+1,ans+cnt+1);
			int tmp=0,flag=0;
			for(int i=1;i<=cnt;i++)
				if(!ans[i]) tmp++;
				else flag=flag || tmp>=n,tmp=0;
			flag=flag || tmp>=n;
			if(!flag){cout<<"Impossible\n";continue;}
			for(int i=1;i<=cnt;i++) cout<<ans[i];
			cout<<"\n"; 
		}else cout<<"Impossible\n";
	}
	fclose(stdin);
	fclose(stdout);
}
