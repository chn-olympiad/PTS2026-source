#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cun[9005][9002];
int sheng[30005],cnt=0;
int a[30005];
//freopen("perm.in","r",stdin);
//freopen("perm.out","w",stdout);
void init(int c, int t) {	
    return;
}
std::vector<int> perm(int n) {
	if(n<=9000){
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				cun[i][j]=-1;
			}
		}
		for(int i=0;i<n;i++){
			a[i]=-1;
		}
		cnt=0;
		if(n==1){
			return std::vector<int>{0};
		}
	    int l=0,r=n-1;
	    while(l<r){
	    	int mid=(l+r)/2;
	    	if(cun[l][mid]!=-1){
	    		if(cun[l][mid]>0){
	    			r=mid;
				}
				else{
					l=mid+1;
				}
			}
			else if(cun[mid+1][r]!=-1){
				if(cun[mid+1][r]>0){
					l=mid+1;
				}
				else{
					r=mid;
				}
			}
			else{
				cun[l][mid]=query(l,mid);
				if(cun[l][mid]>0){
	    			r=mid;
				}
				else{
					l=mid+1;
				}
			}
		}
		int pos1=l;
//		printf("%d ",l);
		a[l]=0;
		l=min(pos1+1,n-1),r=n-1;
		while(l<r){
			int mid=(l+r)/2;
			if(cun[pos1][mid]!=-1){
				if(cun[pos1][mid]>1){
					r=mid;
				}
				else{
					l=mid+1;
				}
			}
			else{
				cun[pos1][mid]=query(pos1,mid);
				if(cun[pos1][mid]>1){
					r=mid;
				}
				else{
					l=mid+1;
				}
			}
		}
		int pos2;
		if(l<n-1){
			pos2=l;
		}
		else{
			if(cun[pos1][l]==-1){
				cun[pos1][l]=query(pos1,l);
			}
			if(cun[pos1][l]>1){
				pos2=l;
			}
			else{
				l=0,r=max(pos1-1,0);
				while(l<r){
					
					int mid=(l+r)/2;
					if(cun[mid][pos1]==-1){
						cun[mid][pos1]=query(mid,pos1);
					}
					if(cun[mid][pos1]>1){
						l=mid;
					}
					else{
						r=mid-1;
					}
				}
				pos2=l;
			}
		}
		a[pos2]=1;
		if(pos1>pos2){
			int t=pos1;
			pos1=pos2;
			pos2=t;
		}
		int now=2;
		while(now<n){
//			printf("1");
			if(cun[pos1][pos2]==-1){
				cun[pos1][pos2]=query(pos1,pos2);
			}
			if(cun[pos1][pos2]>now){
				sheng[++cnt]=now;
				now++;
				continue;
			}
			if(cun[pos1][n-1]==-1){
				cun[pos1][n-1]=query(pos1,n-1);
			}
			if(cun[pos1][n-1]>now){
				l=min(pos2+1,n-1),r=n-1;
				int ans=l;
				while(l<=r){
					int mid=(l+r)/2;
					if(cun[pos1][mid]==-1){
						cun[pos1][mid]=query(pos1,mid);
					}
					if(cun[pos1][mid]>now){
						r=mid-1;
						ans=mid;
					}
					else{
						l=mid+1;
					}
				}
				int t=ans;
				a[t]=now;
				pos2=t;
			}
			else{
				l=0,r=max(pos1-1,0);
				int ans=l;
				while(l<=r){
					int mid=(l+r)/2;
					if(cun[mid][pos2]==-1){
						cun[mid][pos2]=query(mid,pos2);
					}
					if(cun[mid][pos2]>now){
						l=mid+1;
						ans=mid;
					}
					else{
						r=mid-1;
					}
				}
				int t=ans;
				a[t]=now;
				pos1=t;
			}
			now++;
		}
		int zhao=0;
		for(int i=0;i<n;i++){
			if(a[i]==-1){
				a[i]=sheng[++zhao];
			}
		}
		vector<int> ans;
		for(int i=0;i<n;i++){
	//		printf("%d ",a[i]);
			ans.push_back(a[i]);
		}
	//	printf("\n");
		return ans;
	}
	else{
		int cc;
		for(int i=0;i<n;i++){
			a[i]=-1;
		}
		cnt=0;
		if(n==1){
			return std::vector<int>{0};
		}
	    int l=0,r=n-1;
	    while(l<r){
	    	int mid=(l+r)/2;
			int cc=query(l,mid);
			if(cc>0){
	    		r=mid;
			}
			else{
				l=mid+1;
			}
		}
		int pos1=l;
	//	printf("%d ",l);
		a[l]=0;
		l=min(pos1+1,n-1),r=n-1;
		while(l<r){
	//		printf("1");
			int mid=(l+r)/2;
			cc=query(pos1,mid);
			if(cc>1){
				r=mid;
			}
			else{
				l=mid+1;
			}
		}
		int pos2;
		if(l<n-1){
			pos2=l;
		}
		else{
			cc=query(pos1,l);
			if(cc>1){
				pos2=l;
			}
			else{
				l=0,r=max(pos1-1,0);
				while(l<r){
					int mid=(l+r)/2;
					cc=query(mid,pos1);
					if(cc>1){
						l=mid;
					}
					else{
						r=mid-1;
					}
				}
				pos2=l;
			}
		}
		a[pos2]=1;
		if(pos1>pos2){
			int t=pos1;
			pos1=pos2;
			pos2=t;
		}
		int now=2;
		while(now<n){
			cc=query(pos1,pos2);
			if(cc>now){
				sheng[++cnt]=now;
				now++;
				continue;
			}
			cc=query(pos1,n-1);
			if(cc>now){
				l=min(pos2+1,n-1),r=n-1;
				int ans=l;
				while(l<=r){
					int mid=(l+r)/2;
					cc=query(pos1,mid);
					if(cc>now){
						r=mid-1;
						ans=mid;
					}
					else{
						l=mid+1;
					}
				}
				int t=ans;
				a[t]=now;
				pos2=t;
			}
			else{
				l=0,r=max(pos1-1,0);
				int ans=l;
				while(l<=r){
					int mid=(l+r)/2;
					cc=query(mid,pos2);
					if(cc>now){
						l=mid+1;
						ans=mid;
					}
					else{
						r=mid-1;
					}
				}
				int t=ans;
				a[t]=now;
				pos1=t;
			}
			now++;
		}
		int zhao=0;
		for(int i=0;i<n;i++){
			if(a[i]==-1){
				a[i]=sheng[++zhao];
			}
		}
		vector<int> ans;
		for(int i=0;i<n;i++){
			ans.push_back(a[i]);
		}
		return ans;	
	}
}
//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
//        if (l < 0 or r > n - 1 or l > r) {
//            std::cout << "Invalid operation." <<std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
//int query (int l, int r) {
//    return grader::query(l, r);
//}
//
//signed main() {
//    int c, t, m = 0;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n;
//        std::cin >> n;
//        std::vector<int> p(n);
//        for (int j = 0; j < n; j++) std::cin >> p[j];
//        grader::n = n;
//        grader::m = 0;
//        grader::p = p;
//        auto q = perm(n);
//        if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            return 0;
//        }
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
//        m = std::max(m, grader::m);
//    }
//    std::cout << "Correct.\n" << m << std::endl;
//    return 0;
//}
