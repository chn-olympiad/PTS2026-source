#include<bits/stdc++.h>
using namespace std;
const int N=205;
int C,T,n,k,tot;
string s,t,ans;
void dfs(int i,bool is){
	if(ans!=""&&t.length()>ans.length()) return;
	if((int)t.length()>min(15,2*k)) return;
//		cout<<i<<" "<<is<<" "<<t<<endl;
	int m=t.length(); tot=0;
	for(int i=0;i<m&&tot<=k;i++){
		for(int len=1;i+len<=m&&tot<=k;len++){
			if(t.substr(i,len)<s){
//				cout<<t.substr(i,len)<<" "<<s<<endl;
				tot++;
			}
		}
	}
	if(tot>k){
		return;
	}
	if(is){
		if(tot==k){
			if(ans==""||t.length()<ans.length())
				ans=t;
			return;
		}
	}
	if(!is){
		string t1=t;
		t+=s;
		dfs(i+n,1);
		t=t1;
	}
	string t1=t;
	t+='0';
	dfs(i+1,is); t=t1;
	t+='1';
	dfs(i+1,is); t=t1;
	return;
}
int getLen(int sum){
	int res=0;
	while(sum){
//		cout<<111<<endl;
		res++;
		int i=1;
		while(i<n&&sum-i>=0){
			sum-=i;
			res++;
			i++;
		}
	}
	return res;
}
int main(){
//	s="00"; t="000";
//	cout<<(t<s)<<" "<<(s<t)<<endl;
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		cin>>s;
		if(1<=C&&C<=3){
			ans=""; t="";
			dfs(1,0);
			if(ans=="") printf("Impossible\n");
			else cout<<ans<<'\n';
		}else if(4<=C&&C<=6){
			int nw=n*(n+1)/2-1;
			if(nw>k){
				printf("Impossible\n");
				continue;
			}
			t=s;
			int nwLen=0,t1=0,t2=0;
			while(nw<k){
				if(nw+n-1<=k) nw+=n-1,t1++;
				else{
					t2=k-nw;
					nwLen+=getLen(k-nw); nw=k;
				}
			}
			int ii=1,ansLen=n+nwLen+t1,ttt=t1,kkk=t2;
//			cout<<kkk<<endl;
			while(ii<=t1){
				int tmp=n+t1-ii+getLen(t2+ii*(n-1));
//				if(ii==1)cout<<ii<<" "<<tmp<<" "<<t1-ii<<" "<<n<<" "<<ansLen<<endl;
				if(tmp<=ansLen)
					ansLen=tmp,ttt=t1-ii,kkk=t2+ii*(n-1);
				ii++;
			}
			for(int i=1;i<=ttt;i++) t+='0';
			while(kkk){
				t+='1';
				int i=1;
				while(kkk-i>=0){
					t+='0';
					kkk-=i;
					i++;
				}
			}
//			cout<<nw<<endl;
//			int m=t.length(); tot=0;
//			for(int i=0;i<m&&tot<=k;i++){
//				for(int len=1;i+len<=m&&tot<=k;len++){
//					if(t.substr(i,len)<s){
////				cout<<t.substr(i,len)<<" "<<s<<endl;
//						tot++;
//					}
//				}
//			}
//			if(tot!=k) cout<<"!!!!!!!!!!!!!!"<<tot<<endl;
			cout<<t<<'\n';
		}
		
	}
	return 0;
}