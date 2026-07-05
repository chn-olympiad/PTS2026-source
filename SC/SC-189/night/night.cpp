#include<bits/stdc++.h>//20
using namespace std;
int const N=255;
bitset<N> t_bt;
deque<long long> a,b,temp;
long long x;
int c,T,n,m;
inline long long read(){
	char ch=getchar();
	long long res=0;
	int f=1;
	while(!isdigit(ch)){
		if(ch=='-'){
			f=-1;
		}
		ch=getchar();
	}
	while(isdigit(ch)){
		res=(res<<1)+(res<<3)+(ch^48);
		ch=getchar();
	}
	return res*f;
}
inline void print(long long x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		print(x/10);
	}
	putchar((x%10)^48);
}
inline void solve(){
	if(n<=16||n-m<=25){
		long long fir,sec;
		for(int state=0;state<(1<<(n-m));++state){
			t_bt=state;
			temp=a;
			for(int i=0;i<n-m;++i){
				if(!t_bt[i]){
					fir=temp.front();
					temp.pop_front();
					sec=temp.front();
					temp.pop_front();
					temp.push_back(fir^sec);
				}
				else{
					fir=temp.back();
					temp.pop_back();
					sec=temp.back();
					temp.pop_back();
					temp.push_front(fir^sec);
				}
			}
			if(temp==b){
				fputs("Yes\n",stdout);
				for(int i=0;i<n-m;++i){
					print(t_bt[i]+1);
					putchar(' ');
				}
				putchar('\n');
				return;
			}
		}
		fputs("No\n",stdout);
	}
	else if(m==1){
		long long res=0;
		for(int i=0;i<n;++i){
			res^=a[i];
		}
		if(res==b.front()){
			fputs("Yes\n",stdout);
			for(int i=0;i<n-1;++i){
				print(1);
				putchar(' ');
			}
			putchar('\n');
			return;
		}
		fputs("No\n",stdout);
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read();
	T=read();
	while(T--){
		a.clear();
		b.clear();
		n=read();
		m=read();
		for(int i=0;i<n;++i){
			x=read();
			a.push_back(x);
		}
		for(int i=0;i<m;++i){
			x=read();
			b.push_back(x);
		}
		solve();
	}
	return 0;
}
/*

Input#1:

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

Output#1:

Yes
Yes
2
Yes
1 1
No
Yes
2 1 2 1 1

*/