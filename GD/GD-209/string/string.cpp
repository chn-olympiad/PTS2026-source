#include<bits/stdc++.h>
using namespace std;

#define int long long
#define siz(x) ((int)(x).size())
#define me(x,v) memset(x,v,sizeof(x))
#define L(i,l,r) for(int i=(l);i<=(r);i++)
#define R(i,r,l) for(int i=(r);i>=(l);i--)
#define p(a,b) pair<a,b>
#define ve(x) vector<x>
#define wr(...) printf(__VA_ARGS__)
#ifdef DGR
#define dwr(...) printf(__VA_ARGS__)
#else
#define dwr
#endif

#define el "\n"

using sint = signed;
using ll = long long;

char gc() {
	return getchar();
}
void pc(char c) {
	putchar(c);
}
int rd() {
	int ret=0,sgn=0,c=gc();
	while(c<'0'||c>'9') {
		sgn|=(c=='-');
		c=gc();
	}
	while(c>='0'&&c<='9') {
		ret=ret*10+c-'0';
		c=gc();
	}
	return sgn?-ret:ret;
}

constexpr int N=1e6+7;

int n,k;
char inp[N];
bool d[N],s[N];

bool check(int l) {
	int sum=0;
	L(i,1,l) {
		L(j,i,l) {
			bool df=0;
			L(v,1,min(n,j-i+1)) {
				if(d[i+v-1]<s[v]) {
					sum++;
					if(sum>k) {
						return 0;
					}
					df=1;
					break;
				}else if(d[i+v-1]>s[v]){
					df=1;
					break;
				}
			}
			if(!df&&i-j+1<n) {
				sum++;
				if(sum>k) {
					return 0;
				}
			}
		}
	}
	return sum==k;
}

bool e[N],found;
void enm(int l,int idx) {
	if(idx>l) {
		L(i,0,l) {
			L(j,1,i) {
				d[j]=e[j];
			}
			L(j,i+1,i+n) {
				d[j]=s[j-i];
			}
			L(j,i+1,l) {
				d[j+n]=e[j];
			}
		}
		if(check(l+n)) {
			found=1;
		}
		return;
	}
	e[idx]=1;
	enm(l,idx+1);
	if(found) {
		return;
	}
	e[idx]=0;
	enm(l,idx+1);
	if(found) {
		return;
	}
}

void task() {
	n=rd(),k=rd();
	scanf("%s",inp+1);
	L(i,1,n) {
		s[i]=inp[i]-'0';
	}
	found=0;
	int at=0;
	L(l,0,n) {
		enm(l,1);
		if(found) {
			at=l;
			break;
		}
	}
	if(found) {
		L(i,1,at+n) {
			pc(d[i]+'0');
		}
		wr(el);
	} else {
		wr("Impossible\n");
	}
}

sint main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	int c=rd(),t=rd();
	while(t--) {
		task();
	}
}
