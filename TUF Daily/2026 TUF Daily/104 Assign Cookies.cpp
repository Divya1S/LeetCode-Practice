//Two pointer approach (sorting both arrays)
class Solution{    
    public:
    int findMaximumCookieStudents(vector<int>& Student, vector<int>& Cookie){

        sort(Student.begin(), Student.end());
        sort(Cookie.begin(), Cookie.end());

        int n = Student.size();
        int m = Cookie.size();

        int iptr = 0; //pointer for Student
        int jptr = 0; //pointer for Cookie

        while(iptr < n && jptr < m) {
            if (Cookie[jptr] >= Student[iptr]) {
                iptr++; //student satisfied move to next student 
            }
            jptr++; //move to next cookie (either used for too small)
        }
        return iptr; //i equals total number of satisfied students 
    }
};

// TC: O(nlogn + mlogm)
// dominated by sorting both arrays followed by an O(n + m) two pointer pass 

// SC: O(1)