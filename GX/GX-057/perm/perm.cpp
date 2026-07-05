# include "perm.h"
# include <bits/stdc++.h>
using namespace std;

int hashchk[30005];
int chk[30005];
int id;
void init(int c, int t) {
    if (c==9||c==10) id=1;
    return ;
}
std::vector<int> perm(int n) {
    vector<int> s(n);

    if (id == 1)
    {
        s[0]=0;
        chk[0]=1;
        hashchk[0]=1;
        int lst = -1;
        for (int i=n-2;i>0;i--)
        {
            int res = query(0,i);
       //     printf ("%d %d\n",res,lst);
            if (res != lst)
            {
                s[i+1] = res;
                lst = res;
                chk[i+1] = 1;
                hashchk[res] = 1;
            }
        }
        int num=0;
        for  (int i=1;i<n-1;i++)
        {
            if (!chk[i])
            {
                while (hashchk[num])
                {
                    num++;
                }
                s[i] = num;
                hashchk[num]=1;
            }
        }
    }
    else
    {
        int l=0,r=n-1;
        while (l < r)
        {
            int mid = (l+r)/2;
            int res=query(l,mid);
            if (res==0)
            {
                l = mid+1;
            }
            else
            {
                r = mid;
            }
        }
        hashchk[0] = 1;
        chk[s[l]] = 1;

        for (int i=0;i<n;i++) hashchk[i]=chk[i]=0;
        hashchk[s[n-1]] = 1;
        hashchk[s[0]] = 1;

        int lst = -1;
        for (int i=n-2;i>0;i--)
        {
            int res = query(0,i);
       //     printf ("%d %d\n",res,lst);
            if (res != lst)
            {
                s[i+1] = res;
                lst = res;
                chk[i+1] = 1;
                hashchk[res] = 1;
            }
        }
        lst = -1;
        for (int i=1;i<n-1;i++)
        {
            int res = query(i,n-1);
       //     printf ("%d %d\n",res,lst);
            if (res != lst)
            {
                s[i-1] = res;
                lst = res;
                chk[i-1] = 1;
                hashchk[res] = 1;
            }
        }
        int num=0;
        for  (int i=1;i<n-1;i++)
        {
            if (!chk[i])
            {
                while (hashchk[num])
                {
                    num++;
                }
                s[i] = num;
                hashchk[num]=1;
            }
        }
    }

    //printf ("\n");
    return s;
}
