#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int,int>
#define mod 998244353
#define INF 1e18
using namespace std;

int c,t,n,m,a[305],b[305],f[305][305],suf[305],l[305],r[305];

void solve1(){
	int poss=3,flag=0;
	for(int i=4;i<=m;i++){
		for(int j=m,pos=n,now=0,lst=n;;pos--){
			if(j<i){flag=1;break;}
			if(pos==i-1)break;now^=a[pos];
			//cout<<now<<" "<<lst<<" "<<pos<<"\n";
			if(now==b[j]){
				int len=lst-pos+1;
				//cout<<now<<" "<<lst<<" "<<pos<<"\n";
				if(len>=10||len==4||len==7||len==8){
					l[j]=pos;r[j]=lst;j--;lst=pos-1;now=0;
					continue;
				}
			}
		}
		if(flag==1)break;
		if(a[i]==b[i])poss=i;else break;
	}
	if(!flag){
		cout<<"No"<<"\n";return;
	}
	cout<<"Yes"<<"\n";
	for(int i=m;i>=poss+1;i--){
		int len=r[i]-l[i]+1;
		if(len%4==0){
			for(int j=1;j<=len/2;j++)cout<<2<<" ";
		}
		if(len%4==1){
			for(int j=1;j<=(len/4-2)*2;j++)cout<<2<<" ";
			cout<<1<<" "<<2<<" "<<2<<" ";
			cout<<1<<" "<<2<<" "<<2<<" ";
			cout<<1<<" "<<2<<" "<<2<<" ";
		}
		if(len%4==2){
			for(int j=1;j<=(len/4-1)*2;j++)cout<<2<<" ";
			cout<<1<<" "<<2<<" "<<2<<" ";
			cout<<1<<" "<<2<<" "<<2<<" ";
		}
		if(len%4==3){
			for(int j=1;j<=(len/4)*2;j++)cout<<2<<" ";
			cout<<1<<" "<<2<<" "<<2<<" ";
		}
	}
	for(int i=poss+1;i<=m;i++)cout<<1<<" ";
}
//最右边的一块一定是连续的一段

void solve0(){
	int ans=0;
	for(int i=1;i<=n;i++)ans^=a[i];
	if(ans==b[1]){
		cout<<"Yes"<<"\n";
		for(int i=1;i<=n-1;i++)cout<<1<<" ";
	}
	else cout<<"No";
	cout<<"\n";
}

deque<int> q;

void solve2(){
	if(n==m){
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i])goto nxt1; 
		}
		cout<<"Yes\n\n";return;
	}
	nxt1:
	for(int i=0;i<(1<<(n-m));i++){
		for(int j=1;j<=n;j++)q.push_back(a[j]);
		for(int j=0;j<n-m;j++){
			if(i&(1<<j)){
				int a1=q.back();q.pop_back();
				int a2=q.back();q.pop_back();
				int nw=a1^a2;q.push_front(nw);
				//cout<<a1<<"*"<<a2<<" "<<nw<<"\n";
			}
			else{
				int a1=q.front();q.pop_front();
				int a2=q.front();q.pop_front();
				int nw=a1^a2;q.push_back(nw);
				//cout<<a1<<"*"<<a2<<" "<<nw<<"\n";
			}
		}
		//cout<<"\n";
		for(int j=1;j<=m;j++){
			int now=q.front();q.pop_front();
			//cout<<now<<" "<<b[j]<<"\n";
			if(now!=b[j])goto nxt;
		}
		cout<<"Yes"<<"\n";
		for(int j=0;j<n-m;j++){
			cout<<((i>>j)&1)+1<<" ";
		}
		cout<<"\n";return;
		nxt:
		while(!q.empty())q.pop_front();
		continue;
	}
	cout<<"No"<<"\n"; 
}

signed main(){
	ios::sync_with_stdio(false);
	freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c==3)solve0();
		if(c<=2)solve2();
		if(c>=7&&c<=11)solve1();
	}
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

7 1
50 5
1 1 1 153679050 389491256 614762126 330646372 1069961504 145615012 284563638 537707342 38514896 107974554 934701792 450187312 188086376 299817464 1068186386 566779234 1026026190 480258186 802551444 937773636 213834788 449377204 330834010 27558012 614488584 996557804 870689654 234553156 363551418 591437136 401676814 461486792 889464658 399797568 726015708 358002328 1061981638 433799254 379250486 959962772 712979366 112572864 422918006 660589512 728724470 372607314 205507758
1 1 1 55589662 278959470

2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1
*/
