#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    int h[30010] = {0},f[30010] = {0},ans[30010] = {0};
    //int pre[30010],nxt[30010];
    std::set<int> st;
    for (int i = 0; i < n; i++) h[i] = query(i,i);
    std::vector<int> qq;
    if (h[0] == 1){
        f[0] = 1;
        for (int i = 1; i < n; i++){
            f[i] = query(1,i);
            if (f[i] != f[i - 1])  ans[i] = f[i - 1];
        }
        int l = 0;
        bool s[30010] = {0};
        for (int i = 0; i < n; i++){
            if (f[i] > 0){
                s[ans[i]] = 1;
                continue;
            }
            while(l < n && s[l] == 1) l++;
            ans[i] = l,s[l] = 1;
        }
        for (int i = 0; i < n; i++) qq.push_back(ans[i]);
        return qq;
    }
    int l,r;
    for (int i = 0; i < n; i++){
       // pre[i] = i - 1,nxt[i] = i + 1;
        if (h[i] == 1){
            l = i,r = i;
            continue;
        }
        st.insert(i);
    }
    int last = 1;
   // std::cout << l << " " << r << '\n';
    while(0 < l || r < n - 1){
        std::queue<int> q;
       
        //int ll = r + 1,rr = n - 1;
        ///int ans1 = 0,ans2 = 0;
        if (r < n - 1 && query(l,n - 1) != last){
            int ll = r + 1,rr = n - 1,anss = r + 1;
            while(ll <= rr){
                int mid = (ll + rr) >> 1;
                if (query(l,mid) == last) anss = mid + 1,ll = mid + 1;
                else rr = mid - 1;
            }
            r = anss; 
         //   std::cout << l << " " << r <<" " << 1 << '\n';
         //   std::cout << l << " " << anss << '\n';
            int hh = query(l,anss) - 1;
            ans[anss] = last;
            last++;
            std::set<int>::iterator it2 = st.lower_bound(r);
            st.erase(it2);  
            std::set<int>::iterator it1 = st.lower_bound(l); 
            for (std::set<int>::iterator it = it1; it != st.end(); it++){  
                if (last > hh) break;
                int hhh = (*it);
                ans[hhh] = last;
                last++;
                q.push(hhh);
            }
            while(!q.empty()) st.erase(q.front()),q.pop();
        }
        if (0 < l && query(0,r) != last){
            int ll = 0,rr = l - 1,anss = l - 1;
            while(ll <= rr){
                int mid = (ll + rr) >> 1;
                if (query(mid,r) == last) anss = mid - 1,rr = mid - 1;
                else ll = mid + 1;
            }
            l = anss;
            int hh = query(anss,r) - 1;
        //    ans[anss] = last;
         //   last++;
         //   std::cout << l << " " << r <<" " << 2 << '\n';
            std::set<int>::iterator it1 = st.lower_bound(l);
            for (std::set<int>::iterator it = it1; it != st.end(); it++){  
                if (last > hh) break;
                int hhh = (*it);
                ans[hhh] = last;
                last++;
                q.push(hhh);
            }
             while(!q.empty()) st.erase(q.front()),q.pop();
        }
    }
  //  for (int i = 0; i < n; i++) std::cout << ans[i] << " ";
  //  std::cout << 1;
    for (int i = 0; i < n; i++) qq.push_back(ans[i]);
   //std::cout << qq.size() << " ";
    return qq;
    //query(0, 3);
    //query(3, 4);
    //query(1, 5);
    //query(3, 5);
    //return std::vector<int>{4, 2, 5, 3, 0, 1};
}

