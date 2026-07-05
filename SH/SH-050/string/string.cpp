#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,t,n,k,len;
string rd;
ll calc(string st){
	ll ret=0,lth=st.length();
	for(ll i=0;i<lth;i++){
		for(ll j=0;j<len&&i+j<lth;j++){
			if(rd[j]<st[i+j]) break;
			if(rd[j]>st[i+j]){ret+=lth-i-j;break;}
			if(j<len-1) ret++;
		}
	}
	return ret;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>rd;
		len=rd.length();
		bool key=0;
		for(ll l=len;l<=15;l++){
			if(key==1) break;
			for(ll p=0;p<=l-len;p++){
				if(key==1) break;
				for(ll s1=0;s1<(1<<p);s1++){
					if(key==1) break;
					for(ll s2=0;s2<(1<<(l-len-p));s2++){
						string t1,t2,st;
						for(ll i=p-1;i>=0;i--){
							ll mask=(1<<i);
							if(mask&s1) t1+="1";
							else t1+='0';
						}
						for(ll i=l-len-p-1;i>=0;i--){
							ll mask=(1<<i);
							if(mask&s2) t2+='1';
							else t2+='0';
						}
						st=t1+rd+t2;
						//if(t==4) cerr<<st<<"\n";
						//cout<<st<<","<<calc(st)<<"\n";
						if(calc(st)==k){
							cout<<st<<"\n";
							key=1;
							break;
						}
					}
				}
			}
		}
		if(key==0) cout<<"Impossible\n";
	}
	return 0;
}
