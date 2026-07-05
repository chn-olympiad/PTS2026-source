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
	freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);
	int n=5;
	vector<int>p(n);
	for(int i=0;i<n;i++)p[i]=i;
	int mx=0;
    do{
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        vector<vector<int> >a(n,vector<int>(n));
        for(int l=0;l<n;l++)for(int r=l;r<n;r++)a[l][r]=query(l,r);
        for(int i=0;i<n;i++)cout<<p[i]<<' ';
        cout<<":\n\n";
    	int cnt=0;
        for(int l=0;l<n;l++,std::cout<<'\n'){
        	int las=-1;
        	for(int r=0;r<n;r++){
        		if(l>r)cout<<"  ";
        		else cout<<a[l][r]<<' ';
        		if((!l||a[l-1][r]>a[l][r])&&(r==n-1||a[l][r+1]>a[l][r]))
        			cnt++;
	        	// std::cout<<l<<' '<<r<<": "<<query(l,r)<<'\n';
        	}
       	}
       	mx=max(mx,cnt);
       	cout<<cnt<<'\n';
        cout<<'\n';
    }while(next_permutation(p.begin(),p.end()));
    cerr<<mx<<'\n';

    return 0;
}
