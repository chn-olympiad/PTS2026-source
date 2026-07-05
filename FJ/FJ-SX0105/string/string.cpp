#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int n,m,t,c,k,ms;
string s,ss,sss;
int xy(int l,int r){
	int p=0;
	for(int i=l;i<=r;i++){
		if(ss[i]<s[p])return 1;
		if(ss[i]>s[p])return 0;
		p++;
	}
	if(r-l+1<n)return 2;
	else return 0;
}
void dfs(string c,int tot){
	if(tot>k)return;
	int tt=tot,l=c.size();
	if(l>15)return;
	if(tot==k){
		if(l<ms){
			sss=c;
			ms=l;
		}
		return;
	}
	ss="0"+c;
	for(int i=0;i<=l;i++){
		int x=xy(0,i);
		if(x==1){
			tt+=l-i+1;
			break;
		}
		else if(x==0)break;
		else tt++;
	}
	dfs(ss,tt);
	tt=tot;
	ss="1"+c;
	for(int i=0;i<=l;i++){
		int x=xy(0,i);
		if(x==1){
			tt+=l-i+1;
			break;
		}
		else if(x==0)break;
		else tt++;
	}
	dfs(ss,tt);
	tt=tot;
	ss=c+"0";
	for(int i=0;i<=l;i++)
		if(xy(i,l))tt++;
	dfs(ss,tt);
	tt=tot;
	ss=c+"1";
	for(int i=0;i<=l;i++)
		if(xy(i,l))tt++;
	dfs(ss,tt);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;ss=s;m=n;
		if(s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		int cnt=0;
		for(int l=0;l<n;l++){
			for(int r=l;r<n;r++){
				if(xy(l,r))cnt++;
			}
		}
		if(cnt>k){
			cout<<"Impossible\n";
			continue;
		}
		if(cnt==k){
			cout<<ss<<endl;
			continue;
		}
		sss=ss;
		if(c<7&&c>3){
			while(cnt<k){
				cnt+=n-1;
				sss+="0";
			}
			if(cnt>k){
				cout<<"Impossible\n";
				continue;
			}
		}
		else{
			ms=100000;
			dfs(ss,cnt);
		}
		if(sss.size()==s.size()){
			cout<<s.size()<<"Impossible1\n";
			continue;
		}
		cout<<sss<<endl;
	}
	fclose(stdin);fclose(stdout);
    return 0;
}
