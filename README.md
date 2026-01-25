This was my fist "big" proyect, made just for fun while leaning C in muy fist year of university. At the beginning, I just thougth about creating a goodlooking,
clean and "hacker-like" visual interface where you have two modalities: Single player (vs machine) and multiplayer (2 players). My machine AI was, at those days, basically random.

1 year has passed and I thougth about uploading it here so that the proyect doesn't get lost. The main issue was that I coded it for windows at the time, but I'm currently using linux. I needed to make some changes to create a "port" for linux (the windows version has being commented in the code). Finally now you can now compile it on linux and windows. 

Somehow I dind't want my machine AI to be so stupid, specially being an AI student, that would be a bit embarrasing. So I decided to create a second mode for the Single player 
mode, using a search adversarial algorithm: minimax. The algorith itself is very well know and it works really good in semi-small cero sum games, such as this one
(no neeed to even use alpha-betha to cut branches). The minimax that is implemented here has a small heuristic that favors fast winnning and slow looses.

I might also implement a Q-learning algorithm in the future. For now, The game is pretty solid, with 2 levels of AI to play with and a multiplayer mode.

Feel free to experiment with ASCII characters, as they migth vary a bit deppending on the OS and console you are using.

I dind't change the core logic of the code, as I'm very proud of the code desing I came up with years ago. Maybe its not the most efficient one, but it's made by me and that is what matter to me the most.
