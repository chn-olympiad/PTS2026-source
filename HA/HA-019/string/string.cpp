#include<bits/stdc++.h>
#define LL long long
using namespace std;
int n,kk,flag,c,t,co=0,minn=999,sp1,sp2;
string s,s1,ans;
void dfs(string now,int dir,int cnt,int le){
	if(cnt>10) return;
	if(dir==1){
		for(int i=0;i<n+cnt;i++){
			flag=1;
			for(int k=1;k<=min(n+cnt-i,n);k++){
				if(now[i+k-1]=='1'&&s[k-1]=='0'){
					flag=0;
					break;
				}
				if(now[i+k-1]=='0'&&s[k-1]=='1'){
					flag=2;
					break;
				}
			}
			if(flag==1&&n+cnt-i<n){
				flag=2;
			}
			if(flag==2) le--;
		}
	}
	if(dir==-1){
		for(int i=0;i<n+cnt;i++){
			flag=1;
			for(int k=1;k<=min(i+1,n);k++){
				if(now[k-1]=='1'&&s[k-1]=='0'){
					flag=0;
					break;
				}
				if(now[k-1]=='0'&&s[k-1]=='1'){
					flag=2;
					break;
				}
			}
			if(flag==1&&i+1<n){
				flag=2;
			}
			if(flag==2) le--;
		}
	}
	if(le<0) return;
	if(le==0){
		if(cnt<minn){
			minn=cnt;
			ans=now;
		}
		return;
	}
	dfs("0"+now,-1,cnt+1,le);
	dfs(now+"0",1,cnt+1,le);
	dfs("1"+now,-1,cnt+1,le);
	dfs(now+"1",1,cnt+1,le);
}
void d(string now,int le,int cnt,int last){
	if(le<0) return;
	if(le==0){
		co=1;
		cout<<now<<endl;
		return;
	}
	d(now+"0",le-n,cnt+1,cnt+1);
	if(co==1){
		return;
	}
	if(!last||cnt-last+1>=n){
		d(now+"1",le-n+1,cnt+1,last);
		if(co==1){
			return;
		}
	}
	else{
		d(now+"1",le-n,cnt+1,last);	
	}
}
void work(){
	scanf("%d%d",&n,&kk);
	cin>>s;
	co=0;
	minn=999;
	sp1=sp2=1;
	for(int i=0;i<n;i++){
		if(s[i]=='0') sp2=0;
		else sp1=0;
	}
	if(sp1||sp2){
		kk-=(n*(n+1))/2;
		kk++;
		if(kk<0){
			cout<<"Impossible"<<endl;
			return;
		}
		if(sp1){
			while(kk>n-1){
				s=s+"0";
				kk-=(n-1);
			}
			s=s+"1";
			int now=1;
			while(kk){
				if(kk>=now){
					s=s+"0";
					kk-=now;
					now++;
				}
				else{
					now=1;
					s=s+"1";
				}
			}
			cout<<s<<endl;
			return;
		}
		if(sp2){
			d(s,kk,0,0);
			if(co==0){
				cout<<"Impossible"<<endl;
			}
			return;
		}
	}
	if(s=="0"){
		cout<<"Impossible"<<endl;
		return;
		
	}
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			flag=1;
			for(int k=1;k<=j-i+1;k++){
				if(s[i+k-1]=='1'&&s[k-1]=='0'){
					flag=0;
					break;
				}
				if(s[i+k-1]=='0'&&s[k-1]=='1'){
					break;
				}
			}
			if(flag) kk--;
		}
	}
	kk++;
	if(kk<0){
		cout<<"Impossible"<<endl;
		return;
	}
	if(kk==0){
		cout<<s<<endl;
		return;
	}
	dfs(s,0,0,kk);
	if(minn==999){
		cout<<"Impossible"<<endl;
		return;
	}
	cout<<ans<<endl;
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		work();
	}
	return 0;
}

