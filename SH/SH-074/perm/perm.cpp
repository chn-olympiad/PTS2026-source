#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c, int t){
    C = c;
    return;
}
int ret[109][109];
int ret9[30009];
int a[109];
int mex(int l, int r, int n){
    for(int i = 0;i<n;i++){
        bool flag = 1;
        for(int j = l;j<=r;j++){
            if(a[j] == i){
                flag = 0;
                break;
            }
        }
        if(flag) return i;
    }
    return n;
}
int Ans[30009];
bool written[30009];
set<int> st;
std::vector<int> perm(int n) { 
    vector<int> ans;
    
    if(C==1 || C==2 || C==3){
       
        memset(ret,0,sizeof(ret));
        memset(a,0,sizeof(0));
        for(int i = 0;i<n;i++){
            for(int j = i;j<n;j++){
                ret[i][j] = query(i,j);
            }
        }
        for(int i = 0;i<n;i++){
            a[i] = i;
        }
        do{
            bool flag = 1;
            for(int i = 0;i<n;i++){
                for(int j = i;j<n;j++){
                    if(mex(i, j, n)!=ret[i][j]){
                        flag = 0; break;
                    }
                }
                if(!flag){
                    break;
                }
            }
            if(flag){
                for(int i = 0;i<n;i++){
                    ans.push_back(a[i]);
                }
                return ans;
            }
        }while(next_permutation(a,a+n));
        return ans;
    }else if(C==9 || C==10){
        st.clear();
        for(int i = 0;i<n;i++){
            ret9[i] =  query(0, i);
            st.insert(i);
        }
        memset(Ans, -1, sizeof(Ans));
        //memset(written, 0, sizeof(written));
        Ans[0] = 0;
        //written[0] = 1;
        for(int i = 1;i<n;i++){
            if(ret9[i-1]!=ret9[i]){
                Ans[i] = ret9[i-1]; 
                st.erase(ret9[i-1]);
            }
            //written[i] = 1;
            //st.erase(i);
        }
        for(int i = 1;i<n;i++){
            if(Ans[i] == -1){
                Ans[i] = *st.upper_bound(0);
                st.erase(Ans[i]);
            }
        }
        for(int i = 0;i<n;i++){
            ans.push_back(Ans[i]);
        }
        return ans;

    }else if(C==11 || C==12){
        memset(Ans, -1, sizeof(Ans));
        int l = 0, r = n-1;
        int zero_pos = 0;
        while(l<r){
            int mid = (l+r)/2;
            int q = query(l,mid);
            if(q>0){
                r = mid;
            }else{
                l = mid + 1;
            }
        }
        zero_pos = l;
        Ans[zero_pos] = 0;
        l = zero_pos, r= zero_pos;
        int cur = 0;
        while(l!=0 && r!=n-1){
            int q = query(l-1, r);
            if(q==cur+1){
                r++;
                Ans[r] = (++cur);
            }else{
                l--;
                Ans[l] = (++cur);
            }
        }
        if(r==n-1){
            for(int i = l-1;i>=0;i--){
                Ans[i] = (++cur);
            }
        }else{
            for(int i = r+1;i<n;i++){
                Ans[i] = (++cur);
            }
        }
        for(int i = 0; i < n; i++){
            ans.push_back(Ans[i]);
        }
        return ans;
    }
    return ans;
    //g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
}
