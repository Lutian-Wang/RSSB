#pragma once
struct Constraint{W mask,extra;int target;};
template<class Visit> void complete_word(const vector<Constraint>& rows,W yes,W no,Visit& visit){
    if(yes&no)return;
    W choice=0;int smallest=33;
    for(;;){
        W y=yes,n=no;choice=0;smallest=33;
        for(const auto& c:rows){
            auto free=c.mask&~(yes|no),double_free=c.extra&free;
            int need=c.target-popcount(c.mask&yes)-popcount(c.extra&yes);
            int size=popcount(free),remaining=size+popcount(double_free);
            if(need<0||need>remaining)return;
            if(need==0)n|=free;else if(need==remaining)y|=free;
            else{if(need==1)n|=double_free;if(remaining-need==1)y|=double_free;
                 if(size<smallest){smallest=size;choice=free;}}
        }
        if(y&n)return;if(y==yes&&n==no)break;yes=y;no=n;
    }
    W free=~(yes|no);if(!free){visit(yes);return;}
    if(!choice)choice=free;W bit=choice&-choice;
    complete_word(rows,yes|bit,no,visit);complete_word(rows,yes,no|bit,visit);
}
