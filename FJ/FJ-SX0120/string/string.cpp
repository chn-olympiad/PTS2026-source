#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
using ll=long long;

int n,k;
string s;
ll sl;
int calc0(ll tl,int tsz){ // given up?
	if(!(tl^sl)){
		return min(n-1,tsz);
	}
	int pos=__builtin_ctzll(tl^sl);
	if((sl>>pos)&1) return sl;
	return 1; // for not warning
}

int runtot=0; // to check if it will TLE
int calc(const string &t){
	int m=t.size(),ret=0;
	for(int i=0;i<m;i++){
		bool flag=false;
		for(int j=0;i+j<m&&j<n;j++){
			if(flag||t[i+j]<=s[j]){
				if(t[i+j]<s[j]){
					flag=true;
				}
				if(flag||j<n-1){
					ret++;
					//cout<<i<<" "<<i+j<<endl;
				}
			}else{
				break;
			}
			if(j==n-1&&flag){
				ret+=(m-1)-(i+j);
			}
			runtot++;
		}
	}
	return ret;
}
void test0(){
	cin>>n>>k;
	cin>>s;
	//if(s!="000000") return;
	//if(s!="1100"||k!=17) return; // for dbg
	//cout<<calc("011100");
	//return;
	if(s=="0"){
		cout<<"Impossible\n";
		return;
	}
	int cur=0;
	/*
	for(int i=0;i<n;i++){
		bool flag=false;
		for(int j=0;i+j<n;j++){
			if(flag||s[i+j]<=s[j]){
				cur++;
				if(s[i+j]<s[j]) flag=true;
				//cout<<i<<" "<<j<<endl;
			}else{
				break;
			}
		}
	}
	cur--; // for entire s
	*/
	cur=calc(s);
	//cout<<calc(s)<<endl;
	//return;
	if(cur>k){
		cout<<"Impossible\n";
		return;
	}else if(cur==k){
		cout<<s<<"\n";
		return;
	}
	//cout<<cur<<"\n";
	//return;
	string t,ans="nothing~"+string(1000,('^'));
	int u=0;
	if(count(s.begin(),s.end(),'1')){
		while((2*n+1+u)*u<(k-cur)*2) u++;//,cout<<"sign"<<endl;
		if((2*n+1+u)*u==(k-cur)*2){
			cout<<string(u,'0')+s<<"\n";
			return;
		}
	}else{
		while((u+1)*(n-1)+(n-1)*n/2<k) u++;//,cout<<"sign "<<endl;
		if((u+1)*(n-1)+(n-1)*n/2==k){
			cout<<string(u,'0')+s<<"\n";
			return;
		}
	}
	//cout<<u<<endl;
	//return;
	function<void(string&,int)>
	run1=[&](string &nowt,int len){
		int cc=calc(nowt);
		if(cc==k){
			if(nowt.size()<ans.size()){
				ans=nowt;
			}
			return;
		}else if(cc>k){
			return;
		}
		if(len==7){
			return;
		}
		nowt.push_back('0');
		run1(nowt,len+1);
		nowt.back()='1';
		run1(nowt,len+1);
		nowt.pop_back();
	};
	//return; // 
	string temp;
	if(u>=2) temp=string(u-2,'0')+s,run1(temp,0);
	temp=string(u-1,'0')+s;
	run1(temp,0);
	t=string(u,'0')+s;
	temp=string(u,'0')+s;
	//return; // 
	int runtot=0;
	function<void(int)>
	run2=[&](int len){
		//cout<<"temp: "<<temp<<endl;
		if(++runtot>=3e5){
			return;
		}
		//if(runtot%1000000==0) cout<<runtot<<endl;
		int cc=calc(temp);
		if(cc<k){
			return;
		}
		if(cc==k){
			if(temp.size()<ans.size()){
				ans=temp;
			}
			return;
		}
		if(len>=u){
			return;
		}
		run2(len+1);
		temp[len]='1';
		run2(len+1);
		temp[len]='0';
	};
	run2(0);
	if(ans.size()<1000){
		cout<<ans<<"\n";
	}else{
		cout<<t<<"\n";
		// wa!
	}
	//cout<<t<<" no\n";
	//cout<<"Impossible\n";
}
int main(){
	freopen("string5.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t=1;
	cin>>c;
	cin>>t;
	//cout<<c<<" "<<t<<endl;
	//return 0;
	while(t--){
		test0();
		runtot=0;
	}
	return 0;
}
//Win@2026SX_Day1#AK!
