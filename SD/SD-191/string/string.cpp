#include <bits/stdc++.h>
using namespace std;
#define int long long
const int P=998244353;
string nt;
int k,n;
const int N=1e5+10;
namespace special_a{
	void solve(){
		cin >>n>>k>>nt;
		queue<pair<string,int> >q;
		
		int cnt=0;
		for(int i=0;i<nt.size();i++){
			for(int j=i;j<nt.size();j++){
				string now="";
				for(int k=i;k<=j;k++){
					now+=nt[k];
				}
				if(now<nt) cnt++;
			}
		}
		q.push({nt,cnt});
		while(!q.empty()){
			pair<string,int> now=q.front();
			//cout <<now.first<<" "<<now.second<<endl;
			q.pop();
			int val=now.second;
			int cnt0=0;
			int cnt1=0;
			int cnt2=0;
			int cnt3=0;
			string noww="0";
			if(noww<nt) cnt2++;
			for(int i=now.first.size()-1;i>=0;i--){
				noww+=now.first[i];
				string kkk=noww;
				reverse(kkk.begin(),kkk.end());
				if(kkk<nt) cnt2++;
			}noww="1";
			if(noww<nt) cnt3++;
			for(int i=now.first.size()-1;i>=0;i--){
				noww+=now.first[i];
				string kkk=noww;
				reverse(kkk.begin(),kkk.end());
				if(kkk<nt) cnt3++;
			}
			noww="0";
			if(noww<nt) cnt0++;
			for(int i=0;i<now.first.size();i++){
				noww+=now.first[i];
				if(noww<nt) cnt0++;
			}
			noww="1";
			if(noww<nt) cnt1++;
			for(int i=0;i<now.first.size();i++){
				noww+=now.first[i];
				if(noww<nt) cnt1++;
			}
			//cout <<cnt0<<" "<<cnt1<<" "<<cnt2<<" "<<cnt3<<endl;
			if(cnt0+val<k&&cnt0) q.push({'0'+now.first,cnt0+val});
			else if(cnt0+val==k){
				cout <<'0'<<now.first<<endl;
				return;
			}
			if(cnt1+val<k&&cnt1) q.push({'1'+now.first,cnt1+val});
			else if(cnt1+val==k){
				cout <<'1'<<now.first<<endl;
				return;
			}
			if(cnt2+val<k&&cnt2) q.push({now.first+'0',cnt2+val});
			else if(cnt2+val==k){
				cout <<now.first<<'0'<<endl;
				return;
			}
			if(cnt3+val<k&&cnt3) q.push({now.first+'1',cnt3+val});
			else if(cnt3+val==k){
				cout <<now.first<<'1'<<endl;
				return;
			}
		}
		cout <<"Impossible"<<endl;
	}
}
namespace special_b{
	int v[N],w[N],vis[N];
	void init(int n){
		for(int i=1;i<=3010;i++){
			v[i]=max(0ll,(n-1)*(i-n+2))+(min(i,n-2)*min(i+1,n-1))/2;
			w[i]=i;
		}
	}
	void solve(){
		for(int i=0;i<=3010;i++){
			vis[i]=0;		
		}
		cin >>n>>k>>nt;
		init(n);
		vector<int> fir;
		fir.clear();
		queue<pair<int,vector<int> > > q;
		q.push({k,fir});
		vis[k]=1;
		while(!q.empty()){
			pair<int,vector<int> > pii=q.front();
			q.pop();
			vector<int> cnt=pii.second;
			int kkk=pii.first;
			
			if(kkk==0){
				int maxn=cnt[cnt.size()-1];
				for(int i=0;i<cnt.size()-1;i++)maxn=max(maxn,cnt[i]);
				if(maxn<n) continue;
				for(int i=0;i<cnt.size()-1;i++){
					maxn=max(maxn,cnt[i]);
					for(int j=0;j<cnt[i];j++){
						cout <<0;
					}
					cout <<1;
				}
				for(int j=0;j<cnt[cnt.size()-1];j++){
						cout <<0;
					}
					cout <<endl;
				return;
			}
			for(int i=k;i>=1;i--){
				int krc=kkk-v[i];
				if(krc>=0&&!vis[krc]){
					vector<int> newc=cnt;
					newc.push_back(w[i]);
					q.push({krc,newc});
					vis[krc]=1;
					
				}
			}
		}
		cout <<"Impossible"<<endl;
	}
}
int c,task;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >>c>>task;
	while(task--){
		if(c==4||c==5||c==6)special_b::solve();
		else special_a::solve();
	}
}
