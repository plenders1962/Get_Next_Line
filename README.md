*This activity has been created as part of the 42 curriculum by plenders.*

# Description

## project goal
This project was an opportunity to understand how to bring into the CPU and handle, piece by piece, chunks of information (rather than the entirety of it) originating from a given source> The source is identified via a file descriptor (an integer). It can eiher be a fully blown source (such as a book whose author has finished editing), os it can be a fow of data: for instance, a piece of music that is being played, or what the users enters via the standard keyboard entry, or any other source of information which continues producing whilst this process of capturing it chunk by chunk is activated.

## using fd, read, a static variable, and linked lists
For the specific case of "get_next_line", the goal was to build a function destined to be called again and again and designed to deliver the information pointed to by the FD one line at a time (a line being defined as all the characters encountered from the moment the function is called until a '\n' or the end of the file is reached).

We were also asked not to seek to buid the line in one go, as the presence of \n with reasonable frequency is not gauranteed, but to rather use a buffer in order to keep a tight control over the size of the objects being manipulated. We were asked to compare using buffers of various sizes when building the line. With a very small buffer (BUFFER_SIZE = 1), the function reads a line character by character. With a very large buffer, most of the time, on a standard text file, we reach a \n well before the buffer gets filled with new characters. 

The project was also an opportunity to discover the full merits of using a static variable : in this case, when we finish reading a line, it is imperative to keep memorized somewhere whatever is in the buffer (after the '\n') when it is last filled, otherwise that information, which will prove indispensible at the start of building the next line, would no longer be available. It would be lost right after the get_next_line function returns the current line. NB : we were not authorized to use lseek(). Keeping the remainder ('residu') as value of a static variable allows retrieving the left-over from the previous call of get_next_line when the next call to get_next_line starts.

The project was also an opportunity to revisit how to use lists, and to deepen the understanding of malloc and free when working across multiple functions caling each others. 

## main difficulty
One of the toughest challenge was to keep all as a set of no more than 10 functions, all written in 25 lines or less.

# Instructions

## compilation
The defaut BUFFER-SIZE, currenty set at 42, can be easily modified in get_next_line.h.
You can modify BUFFER-SIZE (override that defaut value) when compiling : 
cc -Wall -Wextra -Werror -g -D BUFFER_SIZE=5 get_next_line.c get_next_line_utils.c -o gnl.

## availabe for various FD values : both .txt files and keyboard entries are managed
The get_next_line.c file contains 2 mains which, once you "decomment" the one you choose, it allows testing either for text files or for keyboard entries. The two setups are available but must be properly decommented - recomnmented from there.

Verifying good handling of memory allocation and freeing can then be done using
valgrind --leak-check=full ./gnl t1.txt (having placed t1.txt in the same directory)
A similar test can be made using the standard entry, entering characters followed by "Enter" or by Ctrl+D (may need to hit it twice, a third hit will propery terminate the program)

# Resources
I got good hep from some of my peers on this project. 

I attended 2 peer classes on Friday 4th. The peer class offered at 3pm was super helpful. It explained very well the reasons for using buffers in multiple circumstances, in particular when dealing with a flow of data - and the practical trade offs in real life around sizing buffers. When recording music in a studio for instance, a larger buffer would allow more complex treatment of the information, but woud induce a bigger latency (>80 ms) which is no probem for post recording but could be annoying at the time of recording if what the musician hears in his headset comes with that much delay.   

I also watched the video [understanding get_next_line](https://youtu.be/-Mt2FdJjVno?) and made various searches via wikipedia to better understand the various types of memory.

Also, I used Claude Ai to help me walk my way into debugging the initial versions of the code i had built> I prompted it so that it never provides with the solution to a probem, rather it behaves "socratically" : it asks me questions so as to guide me towards identifying my mistakes.

# Explanation and justification of the algorithm selected

## detailed explanation
The function starts with reading the remainder from the previous call to it and places such remainder (residu) into a the buffer.
The buffer is then sent to a loop where, at each instance of the loop, a node gets added to a list, whose content is a current copy of the buffer, and once that node has been buit, a "read" of the next section of the document referenced by fd is made and fills the buffer (osing whatever it previousy contained). We remain in that loop as long as reading the next chunk of the line doesn't fai, as long as it returns something that is not not void, and as long as that something not void doesn't contain a '\n' character. 
When exiting the loop, if we left it with a buffer containing a '\n' character, one last node is added to the list containing the fraction of the buffer before (and including) the (first) \n it contained, and the rest of the buffer is copied into the static variable "residu", and finally a call is made to a function that goes and concatenate all the contents of all the nodes that have been built since get_next_line was last called, which is what the function must return, after duly freeing whatever bits of memory had been allocated using malloc.

## justification of the algorithm selected
Another approach would have consisted in progressivey building "result" without using linked lists, simply "joining" the next content of the buffer to what has already been accumuated in result. It would have probably been easier from the point of view of number of functions and norminette related constraints. Also, there is silghy less memory to allocate and less overheads (since a node requires twice as much addresses as a string). However I was happy to get an opportunity to use linked ists and, if one technical "in favor" argument has to be made, one can notice that, when using linked lists, each character of the source is copied only twice (when buiding the content of the node and at the end when building 'result') whereas, without linked lists, the first characters are copied n times, the next ones (n - 1) times, the next ones (n - 2) times etc, so it's 2 * n versus n*(n+1)/2 

## Summary 
=>  linked lists allowed LINEAR vs QUADRATIC copying efforts compared with what comes with the alternative approach of repeated join concatenation (using malloc, strcat, free) 

## high level description of the 10 functions deployed
|Name of function | Main role | Comment|
|:---------|:-------------|-----:|
|pl_copy | Copy one existing string into another, inspired from strlcpy | Used to copy buffer into residu and vice versa|
|contains n | Indicates if a string (buffer) contains a '\n' | Triggers end of loop and last node creation with setting of new value for residu|
|reste_ap_n | String of characters following the first '\n' encountered| Will set new value for residu at end of loop|
|pl_lstnew| Creates a new node once buf was filled by a new read| Only fraction of buf until the first \n if any goes into content of node| 
|ft_lstadd_back| Adds the new node to the list| Errors are managed not here but in pl_lstnew| 
|ft2_lstclear| Routine to free the contents & nodes created so far| Called at the end of the line but also if and when malloc error occurs|
|pl_init_resut| Computes the length of result and mallocs it once the linked list is completed | Returns NULL if error|
|finalize_result | Fills result with copies from nodes' contents | Returns NULL if the linked list contains just void content or if malloc of result failed in pl_init_result|
|pl_loop_buf| Handles by delegation of get_next_line the main loop for standard non void, non \n containing buffers, and also handles the case when the buffer contains \n | Returns -1 if any "read" in the loop fails, so as to flag it to get_next_line|
|get_next_line | Core function sets the first stage of the buffer from residu and then delegates the building of the nodes via pl_loop_buf and the final manufacturing of result from the linked list via finalize_result| Frees what must be freed and returns result. Returns NULL if empty string or if any fail occured.| 