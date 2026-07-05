#include "perm.h"
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
 //  if(c==11||c==12)
  // {
       int last=-1;
       int tot=-1;//TT
       std::vector<int> q;
       for(int i=1;i<=n-1;i++)//find remenber to i-1;
       {
            int now=query(i,n-1);
            if(now==last)   {tot=i-2;break;}//turn
            q.push_back(now);
       }
       if(tot==-1)
       {
           int now=query(0,n-2);
           if(now==0)//turn at last
           {
                tot=n-1;
                q.push_back(0);
           }
            else
            {
                tot=n-2;
                q.push_back(now);
            }
       }
       else
       {
          // q.push(0);
           for(int i=tot;i<=n-1;i++)
            {
                int now=query(0,i);
                q.push_back(now);
            }
       }
    return  q;
   //}
}
