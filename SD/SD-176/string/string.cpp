#include<iostream>
#include<string>
using namespace std;

string s;
int n,k;

bool cmp(string a,string b){
	int len=min(a.size(),b.size());
	for(int i=0;i<len;i++){
		if(a[i]<b[i]) return 1;
		if(a[i]>b[i]) return 0;
	}
	return a.size()<b.size();
}

bool ck(string t){
	int len=t.size(),cnt=0;
	bool flag=0;
	string tt;
	for(int l=0;l<len;l++) for(int r=l;r<len;r++){
		tt.clear();
		for(int i=l;i<=r;i++) tt+=t[i];
		cnt+=(tt<s);
		if(cnt>k) return 0;
		flag|=(s==tt);
	}
	return (cnt==k)&&flag;
}

void mian(){
	cin>>n>>k;
	cin>>s;
	for(int len=s.size();len<16;len++){
		for(int i=0;i<(1<<len);i++){
			string t;
			for(int j=0;j<len;j++) t+=(char)(((i>>j)&1)+'0');
			if(ck(t)){cout<<t<<endl;return;}
		}
	}
	cout<<"Impossible"<<endl;
	return;
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;cin>>t>>t;while(t--) mian();
	return 0;
}
