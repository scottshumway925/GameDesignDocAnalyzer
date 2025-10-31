# Game Design Doc Creator & Analyzer

This software is designed to allow for game designers (board and video) to easily create game design documents. The software walks you through all of the basic components of a game design document and formats it nicely for you in a .txt file. You can load in previous game design docs and continue iterating on them as well. Once a design doc has been created, you can have an ai provide a response on it's thoughts about your game given the current market conditions. The response will be saved as another .txt file on your computer.


## Instructions for Build and Use

Steps to build and/or run the software:

1. In order to build the software, you will need to compile the code (as I haven't created a .exe file for it yet) and run it locally on your computer. 
2. For this software to run, you will need to source an API key for an ai LLM model. You will need to add a .env file with your api key in it. I recommend visiting openrouter.ai to source this key, as they have free models that don't require payment to be made.

Instructions for using the software:

1. This software is very simple to use as it is a console app. Simply follow the text prompts and everything else is handled for you!

## Development Environment 

To recreate the development environment, you need the following software and/or libraries with the specified versions:

* Visual Studio 2022 was used as my IDE for this project.
* Cmake version 20 was used. The libraries pulled in using cmake were CPR and nlohmann::json.
* Again, an API key for an LLM will be needed for the ai response functionality. 

## Useful Websites to Learn More

I found these websites useful in developing this software:

* https://openrouter.ai/ for api keys
* https://chatgpt.com/ to teach me how to make API calls for LLMs and how to work with cmake
* https://cmake.org/download/ for cmake

## Future Work

The following items I plan to fix, improve, and/or add to this project in the future:

* [ ] I am going to start by giving the user control over where the files they would like saved will go. I will also be giving the user a choice as to the file names. Currently the file path is set to be in the same directory as the project and will always work with the same file.
* [ ] I would like to make this an app available to all kinds of people. I would like to migrate it away from being a console app and make it either a web app or a launchable app on people's devices.
* [ ] For this project I would like to make the game design document creation utilize ai calls as well. Asking advice on what is smart for a game while creating the document sounds very powerful, and that's a power I would like to put in the hands of the user.
* [ ] Finally, I would like to make this a unity asset that can be utilized in the Unity game engine. Getting live feedback as an indie dev is so powerful and I feel like this will help so many people!