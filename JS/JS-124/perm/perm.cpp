#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
#define F(i,l,r) for(ll i=l;i<=r;i++)
using namespace std;
unordered_map<ll,int> mp;
int qry(ll l,ll r){ll p=(l<<20)|r;return mp.count(p)?mp[p]:mp[p]=query(l,r);}
vector<int> a,gl;
void out(){cout<<"\t\t";for(int x:a)cout<<x<<" ";cout<<"\n";}
void init(int c,int t){return;}
unsigned ll ok[470];
void del(int i){ok[i>>6]&=~(1ull<<(i&63));}
vector<int> perm(int n){
	memset(ok,-1,sizeof ok);///
	mp.clear();a.clear(),gl.clear();F(i,1,n)a.push_back(-1),gl.push_back(-1);
	a[0]=qry(1,n-1),a[n-1]=qry(0,n-2);
	int p=-1;
	if(!a[0])p=0;else if(!a[n-1])p=n-1;
	else{int l=1,r=n-2;p=n-1;
		while(l<=r){int mid=l+r>>1;if(!qry(0,mid))l=mid+1;else p=mid,r=mid-1;}
		a[p]=0;
	}
	int l=p,r=p,x=l,y=r;
	F(i,1,n-1){
		if(a[0]==i)l=0;else if(a[n-1]==i)r=n-1;
		else if(qry(l,r)>i)gl[i]=l;
		else{
//			if(qry(x,y)==i)l=x,r=y;
			x=l,y=r;
			while(qry(x,y)==i){if(x>0)x--;if(y<n-1)y++;}
			if(qry(l,y)>i)a[y]=i,r=y;
			else a[x]=i,l=x;
		}
	}
	F(i,0,n-1)if(a[i]>=0)del(i);
	F(i,1,n-1)if(gl[i]>=0){
		int p=gl[i],x;
		while(p&63){
			if(a[p]==-1){a[p]=i,del(p);goto Z;}
			p++;
		}
		p>>=6;
		while(!ok[p])p++;
		x=(p<<6)+__lg(ok[p]&-ok[p]);
		a[x]=i,del(x);
		Z:;
	}
	return a;
}
/*
ll a[30005];
int main(){
	freopen("perm5.in","w",stdout);
	cout<<"0 30\n";
	mt19937 ra(time(0));
	F(T,1,30){
		ll n=30000;
		cout<<n<<"\n";
		unordered_map<int,int> mp;
		if(T==1)F(i,0,n-1)cout<<i<<" ";
		else if(T==2)F(i,1,n)cout<<n-i<<" ";
		else if(T==3){
			for(int i=0;i<n;i+=2)cout<<i<<" ";
			for(int i=(n&1)?n:n-1;i>=0 ;i-=2)cout<<i<<" ";
		}else if(T==4){
			for(int i=(n&1)?n:n-1;i>=0 ;i-=2)cout<<i<<" ";
			for(int i=0;i<n;i+=2)cout<<i<<" ";
		}else{
			F(i,1,n){
				ll x=ra()%n;
				while(mp[x])x=ra()%n;
				a[i-1]=x,mp[x]=1;
			}
			if(T<=10)F(j,1,2){
				int l=ra()%n,r=ra()%n;if(l>r)swap(l,r);
				if(T<=6)sort(a+l,a+r+1);
				else if(T<=8)sort(a+l,a+r+1,[](ll x,ll y){return x>y;});
				else if(ra()&1)sort(a+l,a+r+1);
				else sort(a+l,a+r+1,[](ll x,ll y){return x>y;});
			}else if(T<=16)F(j,1,10){
				int l=ra()%n,r=ra()%n;if(l>r)swap(l,r);
				if(T<=12)sort(a+l,a+r+1);
				else if(T<=14)sort(a+l,a+r+1,[](ll x,ll y){return x>y;});
				else if(ra()&1)sort(a+l,a+r+1);
				else sort(a+l,a+r+1,[](ll x,ll y){return x>y;});
			}else if(T<=20){
				int p=ra()%n;
				sort(a,a+p);
				sort(a+p,a+n,[](ll x,ll y){return x>y;});
			}else if(T<=24){
				int p=ra()%n;
				sort(a,a+p,[](ll x,ll y){return x>y;});
				sort(a+p,a+n);
			}
			F(i,0,n-1)cout<<a[i]<<' ';
		}
		cout<<"\n";
	}
	return 0;
}
#include <bits/stdc++.h>
#define ll long long
#define F(i,l,r) for(ll i=l;i<=r;i++)
using namespace std;
int query(int l,int r){cout<<"\t"<<l<<" "<<r<<"\n";int x;cin>>x;return x;}
//my code
int main(){
	int c=0,t=1;//cin>>c>>t;
	init(c,t);
	while(t--){int n;cin>>n;
		auto w=perm(n);
		for(int x:w)cout<<x<<" ";cout<<"\n";
	}return 0;
}
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
	mt19937 ra(time(0));
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    auto st=clock();
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        if(n<2000)for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        else{
			int x=ra()%n,y=ra()%n;
			int l=min(x,y),r=max(x,y);
			    int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
		}
        m = std::max(m, grader::m);
        std::cout<<grader::m<<" ";
        if(i%10==0)printf("%.3lf\n",(clock()-st)/(double)CLOCKS_PER_SEC),st=clock();
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
./perm < perm1.in
./perm < perm2.in
./perm < perm3.in
./perm < perm4.in
./perm < perm5.in
./perm < perm6.in
./perm < perm7.in
*/
