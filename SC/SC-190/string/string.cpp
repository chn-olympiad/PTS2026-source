#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c,t,n,k;
string s,ans,nw,rans;
queue<string>qq;
vector<string>tt;
bool bfs(string st,bool nd){
	while(qq.size())qq.pop();
	qq.emplace(st);
	while(!qq.empty()){
		nw=qq.front();qq.pop();
		int tmp=nw.find(s);
		if((tmp>=0)||nd){
			tt.clear();int u=nw.size();
			for(int l=0;l<u;l++){
				for(int r=l;r<u;r++)tt.emplace_back(nw.substr(l,r-l+1));
			}
			sort(tt.begin(),tt.end());
			if(lower_bound(tt.begin(),tt.end(),s)-tt.begin()==k){
				ans=nw;
				return 0;
			}
		}
		if(nw.size()==15)continue;
		qq.emplace(nw+'1');
		qq.emplace(nw+'0');
	}
	return 1;
}
int main(){
	freopen("string2.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(1<=c&&c<=3){
			if(bfs("",0))cout<<"Impossible"<<'\n';
			else cout<<ans<<'\n';
		}
		else if(4<=c&&c<=6){
			if((n+2)*(n-1)/2>k)
				cout<<"Impossible"<<'\n';
			else{
				int nd=(k+(n-2)*(n-1)/2);
				int l1=nd/(n-1),rs=nd%(n-1);
				if(rs==0){
					for(int i=1;i<=l1;i++)cout<<'0';
					cout<<'\n';
				}else{
					int kk=k;rans="";
					for(int cnt=1;cnt<=15;cnt++,l1--){
						int hv=(n-1)*l1-(n-2)*(n-1)/2;
						k=kk-hv;
						if(!bfs("1",1)){
							string tmp="";
							for(int i=1;i<=l1;i++)tmp+='0';
							tmp+=ans;
							if(tmp.size()<rans.size()||rans.empty())
								rans=tmp;
						}
					}
					cout<<rans<<'\n';
				}
			}
		}
		else if(7<=c&&c<=9){
			if((n+2)*(n-1)/2>k)
				cout<<"Impossible"<<'\n';
			else{
				
			}
		}
	}
	return 0;
}