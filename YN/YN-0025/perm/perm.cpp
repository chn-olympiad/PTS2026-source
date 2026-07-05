//双指针朴素算法

#include "perm.h"
void init(int c,int t) {
    return;
}

std::vector<int> perm(int n) {
    int cen;
    for (int i=0;i<=n-1;++i) { //找0的位置
        if (query(i,i)==1) {
            cen=i;
            break;
        }
    }

    std::vector<bool> know(n,false);
    std::vector<int> ans(n,-1);
    int left=cen,right=cen;
    know[0]=true;
    ans[cen]=0;
    int pre_mex=1;//前面mex的数
    int now_mex;//目前区间mex的数
    int diff;
    int pre_left=left,pre_right=right;

    while (pre_mex<n) {
        diff=0;
        
        if (right<n) {
            pre_right=right;
            do {
                ++right;
                if (right>=n) break;
                now_mex=query(left,right);
            } while (now_mex==pre_mex) ;

            if (right!=n) {
                know[now_mex-1]=true;
                ans[right]=pre_mex;
                //std::cout<<"in"<<right<<"block"<<pre_mex<<"\n";
                diff=now_mex-pre_mex-1;
            } else right=pre_right;

        }

        if (diff>0) { //填数
            int start=pre_mex+1;
            int end=now_mex-1;
            for (int i=left;i<=right;++i) {
                if (start>end) break;
                if (ans[i]==-1) {
                    //std::cout<<"in"<<i<<"block"<<start<<"\n";
                    ans[i]=start;
                    know[start]=true;
                    ++start;
                }
            }
        }
        pre_mex=now_mex;

        
        if (left>=0) {
            pre_left=left;
            do {
                --left;
                if (left<0) break;
                now_mex=query(left,right);
            } while (now_mex==pre_mex) ;

            if (left!=-1) {
                know[now_mex-1]=true;
                ans[left]=pre_mex;
                //std::cout<<"next in"<<left<<"block"<<pre_mex<<"\n";
                diff=now_mex-pre_mex-1;
            } else left=pre_left;

        }

        if (diff>0) { //填数
            int start=pre_mex+1;
            int end=now_mex-1;
            for (int i=left;i<=right;++i) {
                if (start>end) break;
                if (ans[i]==-1) {
                    //std::cout<<"in"<<i<<"block"<<start<<"\n";
                    ans[i]=start;
                    know[start]=true;
                    ++start;
                }
            }
        }
        pre_mex=now_mex;
    }
    return ans;
}

