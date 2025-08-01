# Assignment 2: Answers

**Complete this document, commit your changes to Github and submit the repository URL to Canvas.** Keep your answers short and precise.

Your Name: Jiale Fan 48299801

No used free extension: [ ] 24 hrs or [ ] 48 hrs

Use early submission: [x] Early submission (48 hrs)



## UML Diagram

Add your UML class diagram here.

Replace the following image with your diagram. You can draw it by hand and take a photo.


## Answers

1. How do you train the model and how do you classify a new tweet? Give a short description of the main steps.

   I used tokenlized each DSString word I get from each tweet. and give each token a frequncy based on the sentiment the word appears. and use the frequncy of each token to predict the new tweew by adding each word's frequncy in the new tweet.

2. How long did your code take for training and what is the time complexity of your training implementation (Big-Oh notation)? Remember that training includes reading the tweets, breaking it into words, counting, ... Explain why you get this complexity (e.g., what does `N` stand for and how do your data structures/algorithms affect the complexity).

Training is about 3 seconds, the total time to run the code is (Elapsed time: 9.46477 seconds). , and the time comlexity in Big-O is O(n^3). why I get this comlexity is I used 2 while loops and a for loop for training. 

3. How long did your code take for classification and what is the time complexity of your classification implementation (Big-Oh notation)? Explain why.

The time my code take for classification is around 2 seconds, the total time to run the code is (Elapsed time: 9.46477 seconds). The time complexity in Big-O is O(n^3).why I get this comlexity is I used 2 while loops and a for loop for classification. 

4. How do you know that you use proper memory management? I.e., how do you know that you do not have
   a memory leak?
   I used the valgrind to check for memory leak.
   ==20277==
   ==20277== HEAP SUMMARY:
   ==20277== in use at exit: 0 bytes in 0 blocks
   ==20277== total heap usage: 280,303,434 allocs, 280,303,434 frees, 1, 733,229, 156 bytes allocated
   ==20277==
   ==20277== All heap blocks were freed -- no leaks are possible
   ==20277==
5. What was the most challenging part of the assignment?
   The most challenging part was to improve my accuracy.