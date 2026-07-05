#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=3005;
int n,k;
string s,t;
bool check_A() {return n<=15;}
int get(int S,int i) {return (bool)((S>>i)&1);}
bool check1(int S,int len) {
	for(int i=0;i<len;i++) {
		bool flag=true;
		for(int j=1;j<=n;j++) {
			int idx=i+j-1;
			if(idx>len) {flag=false; break;}
			int x=get(S,idx);
			if(s[j-1]-'0'!=x) {flag=false; break;}
		}
		if(flag) return true;
	}	
	return false;
}
int count(int S,int len) {
	int cnt=0;
	for(int i=0;i<len;i++) {
		bool flag=false;
		for(int j=i;j<len;j++) {
			int x=get(S,j);
			int idx=j-i;
			if(x<s[idx]-'0') {
//				cout<<i<<' '<<j<<'\n';
				cnt++;
				flag=true;
				
			}
			else if(flag||(x==s[idx]-'0'&&idx<s.size()-1)) {
//				cout<<i<<' '<<j<<'\n';
				cnt++; 
			}
			else break;
		}
	}
	return cnt;
}
void print(int S,int len) {
	for(int i=0;i<len;i++) cout<<get(S,i);
	cout<<'\n';
}
void work_A() {
	for(int len=n-1;len<=15;len++) {
		for(int S=0;S<(1<<len);S++) {
			bool flag1=true,flag2=true;
			flag1=check1(S,len);
//			cout<<flag1<<'\n';
			if(!flag1) continue;
			int cnt=count(S,len);
//			cout<<cnt<<'\n';
			if(cnt!=k) continue;
			print(S,len);
			return ;
		}
	}
	cout<<"Impossible\n";
}
bool check_B() {
	for(int i=0;i<n;i++) 
		if(s[i]!='0') return false;
	return true;
}
void work_B() {
	if((n+1)*n/2-1>k) {cout<<"Impossible\n"; return ;}
	int res=(n+1)*n/2-1;
	int minl=1e9,mind=0,K=k;
	for(int d=1;d<=3;d++) {
		res=(n+1)*n/2-1;
		int len=0; k=K;
		for(int i=1;i;i++) {
			if((k-res)<d*(n-1)) {
				k-=res;
				len+=n+i-1; 
				break;
			}
			res+=n-1;
		}
		while(k) {
			for(int i=1;i<=n;i++) {
				if(i*(i+1)/2>k) {
					i--;
					k-=i*(i+1)/2;
					len+=i+1;
					break;
				}
			}
		}
		if(len<minl) minl=len,mind=d;
	}
	res=(n+1)*n/2-1;
	k=K;
	for(int i=1;i;i++) {
		if((k-res)<mind*(n-1)) {
			k-=res;
			for(int j=1;j<=n+i-1;j++) cout<<0;
			break;
		}
		res+=n-1;
	}
	while(k) {
		for(int i=1;i<=n;i++) {
			if(i*(i+1)/2>k) {
				i--;
				k-=i*(i+1)/2;
				cout<<1;
				for(int j=1;j<=i;j++) cout<<0;
				break;
			}
		}
	}
	cout<<'\n';
}
bool check_C() {
	for(int i=0;i<n;i++)
		if(s[i]!='1') return false;
	return true;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.txt","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--) {
		cin>>n>>k>>s;
		if(check_B()) work_B();
		else if(check_A()) work_A();
	}
} 
/*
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

10
Impossible
0101
011100
001100

7 2000
0000000
*/
