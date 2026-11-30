# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## COS119: Computer Science

- **Jared Strickland**
- **November 30, 2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- `clear`: Clear the Screen
- `pwd`: Print the "Working Directory"
- `ls`: List files and folders
- `ls -a`: List files and folders, including invisible files
- `ls -lh`: List all files and folders, in human readable form
- `cd <directory>`: Change directory
- `cd /`: Change directory, go to root directory
- `cd ~`: Change directory and go to user home directory
- `cd ..`: Change directory, go up one folder level
- `cd ../..`: Change directory, go up two folder levels
- `cd ~/Desktop`: Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

Dragging a folder into the Terminal after typing `cd ` automatically pastes the full file path of that folder into the command line. Pressing Return immediately changes the current working directory to that folder without having to manually type out the entire path.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

1. **Local Version Control Systems (LVCS):** Stores version history and file changes in a simple database on your local computer. It is easy to use for a single person, but it does not support collaboration and risks losing everything if the local drive fails. 
2. **Centralized Version Control Systems (CVCS):** Uses a single central server to store all versioned files, while developers check out files from that server. It makes collaboration easier, but if the central server goes down, nobody can save changes or access history. 
3. **Distributed Version Control Systems (DVCS):** Every developer clones a full copy of the repository, including its entire commit history, onto their local machine (such as Git). If a server fails, any local copy can restore it, and developers can work offline and merge changes later.

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- `git clone <repository-url>`: Clone a repository
- `git config --global user.name "Your Name"`: Set-up a global user name
- `git config --global user.email "your@email.com"`: Set-up a global email address (to match my GitHub account email)
- `git status`: Shows the current state of your directory and staging area
- `git add <file>` (or `git add .`): Add modified files to the next commit
- `git commit -m "Your commit message"`: Make a commit with a new message
- `git log`: Show my commit history
- `git help`: Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

1. Open your repository on GitHub, click the green **Code** button, select the **HTTPS** tab, and copy the repository URL. 
2. Open Terminal and navigate to the local folder where you want to store your project using `cd`. 
3. Run `git clone <copied-HTTPS-URL>` to download the repository to your machine (or, if linking an existing local repo, run `git remote add origin <copied-HTTPS-URL>`). 
4. Set your global Git username and email if you haven't already (`git config --global user.name` and `user.email`). 
5. When you push changes for the first time with `git push`, authenticate with your GitHub account through the browser prompt or a Personal Access Token (PAT) via Git Credential Manager.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
A `.gitignore` file tells Git which files and folders to intentionally ignore and leave untracked. This keeps temporary files, compiled binaries, local IDE settings, and sensitive data out of your commit history and remote repository.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
`.DS_Store` (Desktop Services Store) is a hidden file automatically created by macOS in folders to store custom view settings like icon positions and window size. You want to ignore it because it is specific to a single Mac user's system, adds clutter to the repository, and can cause unnecessary merge conflicts.

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
In a Visual Studio C++ project, you should ignore the `.vs/`, `x64/`, `Debug/`, and `Release/` folders. These contain local IDE cache files and compiled build binaries that are large, change every time you build, and can be regenerated automatically by Visual Studio on any machine.

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

The official Git Book (`git-scm.com`) and GitHub Docs were the most helpful resources this week because they explain both the exact command syntax and the reasoning behind workflows like `.gitignore` and HTTPS authentication in a clear, searchable format.

**Terminal Commands**
[GNU Bash / Command Line Reference (SS64)](https://ss64.com/bash/) 
**Three Types of Version Control**
[Git Book - About Version Control](https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control) 
**Git Commands**
[Git Official Reference Documentation](https://git-scm.com/docs)
**Connecting to GitHub using Terminal**
[GitHub Docs - Cloning a Repository](https://docs.github.com/en/repositories/creating-and-managing-repositories/cloning-a-repository) 
**Using .gitignore and Why it's Important**
[GitHub Docs - Ignoring Files](https://docs.github.com/en/get-started/getting-started-with-git/ignoring-files)
