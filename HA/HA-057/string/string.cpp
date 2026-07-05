#include<bits/stdc++.h> 
using namespace std;

#define ll long long
#define foru(a,b,c) for(ll a=b;a<=c;a++)
#define endl "\n"

ll c,t;
const string ZeRo="0",OnE="1";
vector<vector<ll> >a(5000);

string min(string a,string b){
	return (a<b)?a:b;
}

void init(){
	ll n,k,cnt=0;
	cin>>n>>k;
	string s;
	cin>>s;
	if(s=="0"){
		cout<<"Impossible"<<endl;
		return;
	}
	foru(i,0,n-1){
		foru(j,i,n-1){
			if(s.substr(i,j-i+1)<s){
				cnt++;
			}
		}
	}
	if(cnt==k){
		cout<<s<<endl;
		return;
	}
	if(cnt>k){
		cout<<"Impossible"<<endl;
		return;
	}
	queue<pair<string,ll> >q;
	q.push({s,cnt});
	bool ck=0;
	while(!q.empty()){
		string st=q.front().first;
		ll ct=q.front().second,tmp;
		q.pop();
		if(ct==k){
			if(ck){
				return;
			}
			cout<<st<<endl;
			ck=1;
			continue;
		}
		//1
		string st1=ZeRo+st;
		ll tcnt=0;
		foru(i,0,st1.size()-1){
			foru(j,i,st1.size()-1){
				if(st1.substr(i,j-i+1)<s){
					tcnt++;
				}
			}
		}
		if(tcnt<=k){
			q.push({st1,tcnt});
		}
		//2
		string st2=OnE+st;
		tcnt=0;
		foru(i,0,st2.size()-1){
			foru(j,i,st2.size()-1){
				if(st2.substr(i,j-i+1)<s){
					tcnt++;
				}
			}
		}
		if(tcnt<=k){
			q.push({st2,tcnt});
		}
		//3
		string st3=st+ZeRo;
		tcnt=0;
		foru(i,0,st3.size()-1){
			foru(j,i,st3.size()-1){
				if(st3.substr(i,j-i+1)<s){
					tcnt++;
				}
			}
		}
		if(tcnt<=k){
			q.push({st3,tcnt});
		}
		//4
		string st4=st+OnE;
		tcnt=0;
		foru(i,0,st4.size()-1){
			foru(j,i,st4.size()-1){
				if(st4.substr(i,j-i+1)<s){
					tcnt++;
				}
			}
		}
		if(tcnt<=k){
			q.push({st4,tcnt});
		}
	}
	if(!ck){
		cout<<"Impossible"<<endl;
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		init();
	}
	return 0;
}/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
