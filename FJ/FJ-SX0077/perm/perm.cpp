#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

string flag;

void init(int c, int t) {
    if(c == 9 || c == 10){
        flag="A";
    }else if(c==11 || c==12){
        flag="B";
    }else{
        flag="N";
    }
    return;
}

vector<int>permA(int n){
    vector<bool>used(n+1);
    vector<int>nums(n);
    used[0]=1;
    int lastNum = 0;
    for(int i=1;i<n-1;i++){
        int nq = query(0, i);
        if(nq!=lastNum){
            used[lastNum]=1;
            nums[i]=lastNum;
            lastNum=nq;
        }
    }
    int nq = n;
    if(nq!=lastNum){
        used[lastNum]=1;
        nums[n-1]=lastNum;
        lastNum=nq;
    }

    int pointer=1;
    for(int i=1;i<n;i++){
        if(nums[i]!=0){
            continue;
        }
        while(used[pointer]==1){
            pointer++;
        }
        nums[i] = pointer ;
        used[pointer] =1;
    }

    return nums;
}

vector<int>permB(int n){
    vector<int>nums(n);
    //div search
    int l=0,r=n-1;
    while(r-l){
        if(query(l,(r-l)/2+l)==0){
            l = (r-l)/2+l+1;
        }else{
            r = (r-l)/2+l;
        }
    }

    for(int i=1;i<n;i++){
        if((l-0)>(n-1-r)){
            int nq=query(0,r);
            if(nq<=i){
                r++;
                nums[r]=i;
            }else{
                while(i<nq){
                    l--;
                    nums[l]=i;
                    i++;
                }
                i--;
            }
        }else{
            int nq=query(l,n-1);
            if(nq<=i){
                l--;
                nums[l]=i;
            }else{
                while(i<nq){
                    r++;
                    nums[r]=i;
                    i++;
                }
                i--;
            }
        }
    }

    return nums;
}

vector<int>permN(int n){
    vector<int>nums(n,-1);
    vector<bool>used(n,0);
    int pointer=1;
    //div search 0
    int l=0,r=n-1;
    while(r-l){
        if(query(l,(r-l)/2+l)==0){
            l = (r-l)/2+l+1;
        }else{
            r = (r-l)/2+l;
        }
    }
    nums[l]=0;
    used[0]=1;

    int nq,turn,lastq=1;
    for(int i=1;i<n;i++){
        if((l-0)>(n-1-r)){
            int nq=query(0,r);
            if(nq<=i){
                //left
                turn=1;
            }else{
                turn=-1;
            }
        }else{
            int nq=query(l,n-1);
            if(nq<=i){
                turn=-1;
            }else{
                turn=1;
            }
        }

        if(turn == 1){
            do{
                r++;
                nq=query(l,r);
            }while(nq<=lastq);
            nums[r]=lastq;
            used[lastq]=1;
            lastq=nq;

            for(int j=l;j<r;j++){
                if(i>=nq){
                    break;
                }
                if(nums[j]!=-1){
                    continue;
                }
                while(used[pointer]==1){
                    pointer++;
                }
                if(pointer>=nq  ){
                    break;
                }
                i++;
                nums[j]=pointer;
                used[pointer]=1;
                pointer++;
            }
        }
        if(turn == -1){
            do{
                l--;
                nq=query(l,r);
            }while(nq<=lastq);
            nums[l]=lastq;
            used[lastq]=1;
            lastq=nq;

            for(int j=l;j<r;j++){
                if(i>=nq){
                    break;
                }
                if(nums[j]!=-1){
                    continue;
                }
                while(used[pointer]==1){
                    pointer++;
                }
                if(pointer>=nq){
                    break;
                }
                i++;
                nums[j]=pointer;
                used[pointer]=1;
                pointer++;
            }
        }
    }
    return nums;
}

std::vector<int> perm(int n) {
    if(flag=="A"){
        return permA(n);
    }else if(flag=="B"){
        return permB(n);
    }else{
        return permN(n);
    }
}
