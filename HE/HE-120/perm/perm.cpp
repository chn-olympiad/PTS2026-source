#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t){
    return;
}

std::vector<int> perm(int n){
    std::vector<int> ans(n),res(n);
    std::vector<bool> vis(n,false);
    res[0]=query(1,n-1);
    int id=-1;
    bool flag=(res[0]!=0);//ÔÚ¿éÓÒ 
    if (res[0]==0){
		flag=false;
		id=0;
		res[0]=1;
	}
    for (int i=1;i<n-1;i++){
    	res[i]=(flag?query(i+1,n-1):query(0,i));
    	if (flag&&res[i]==0){
    		flag=false;
    		id=i;
    		res[i]=query(0,i);
		}
	}
	if (flag){
		flag=false;
		id=n-1;
	}
	std::vector<std::pair<int,int> > v;
	if (id){
		ans[0]=res[0];
		vis[ans[0]]=true;
	}
	ans[id]=0;
	vis[0]=true;
	if (id!=n-1){
		ans[n-1]=res[n-2];
		vis[ans[n-1]]=true;
	}
	for (int i=1;i<id;i++)
		if (res[i]<res[i-1]){
			ans[i]=res[i];
			vis[ans[i]]=true;
		}else v.push_back({res[i],i});
	for (int i=id+1;i<n-1;i++)
		if (res[i]>res[i-1]){
			ans[i]=res[i-1];
			vis[ans[i]]=true;
		}else v.push_back({res[i],i});
	sort(v.begin(),v.end(),std::greater<std::pair<int,int> >());
	int tot=n-1;
	for (auto j:v){
		int y=j.second;
		while (tot&&vis[tot]) --tot;
		ans[y]=tot;
		vis[tot]=true;
	}
    return ans;
}

/*
#include<bits/stdc++.h>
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

int cnt=0;
int query (int l, int r) {
	++cnt;
    return grader::query(l, r);
}

std::vector<int> perm(int n){
    std::vector<int> ans(n),res(n);
    std::vector<bool> vis(n,false);
    res[0]=query(1,n-1);
    int id=-1;
    bool flag=(res[0]!=0);//ÔÚ¿éÓÒ 
    if (res[0]==0){
		flag=false;
		id=0;
		res[0]=1;
	}
    for (int i=1;i<n-1;i++){
    	res[i]=(flag?query(i+1,n-1):query(0,i));
    	if (flag&&res[i]==0){
    		flag=false;
    		id=i;
    		res[i]=query(0,i);
		}
	}
	if (flag){
		flag=false;
		id=n-1;
	}
	vector<pair<int,int> > v;
	if (id){
		ans[0]=res[0];
		vis[ans[0]]=true;
	}
	ans[id]=0;
	vis[0]=true;
	if (id!=n-1){
		ans[n-1]=res[n-2];
		vis[ans[n-1]]=true;
	}
	for (int i=1;i<id;i++)
		if (res[i]<res[i-1]){
			ans[i]=res[i];
			vis[ans[i]]=true;
		}else v.push_back({res[i],i});
	for (int i=id+1;i<n-1;i++)
		if (res[i]>res[i-1]){
			ans[i]=res[i-1];
			vis[ans[i]]=true;
		}else v.push_back({res[i],i});
	sort(v.begin(),v.end(),greater<pair<int,int> >());
	int tot=n-1;
	for (auto j:v){
		int x=j.first,y=j.second;
		while (tot&&vis[tot]) --tot;
		ans[y]=tot;
		vis[tot]=true;
	}
    return ans;
}
inline void print(int n,vector<int> &p,vector<int> &q){
	puts("Input: \n");
	cout<<n<<'\n';
    for (int j:p) cout<<j<<' ';puts("");
}
int main(){
	srand(time(0));
//	freopen("perm2.in","r",stdin);
    for (int tot=1;; tot++) {
        int n=100;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) p[j]=j;
        random_shuffle(p.begin(),p.end());
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        cnt=0;
        auto q = perm(n);
        if (cnt>n){
        	printf("Wrong Answer on %dth test!\n",tot);
            print(n,p,q);
            return 0;
		}
        if (static_cast<int>(q.size()) != n) {
            printf("Runtime Error on %dth test!\n",tot);
            print(n,p,q);
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                printf("Wrong Answer on %dth test!\n",tot);
                print(n,p,q);
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    printf("Wrong Answer on %dth test!\n",tot);
                	print(n,p,q);
                    return 0;
                }
            }
        if ((tot%10!=1&&tot%10!=2)||tot==11||tot==12) printf("Accepted on the %dth test!\n",tot);
        else if (tot%10==1) printf("Accepted on the %dst test!\n",tot);
        else printf("Accepted on the %dnd test!\n",tot);
//        print(n,p,q);
    }
	return 0;
}
*/
