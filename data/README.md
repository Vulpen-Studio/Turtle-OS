# Pictures

Turtle-OS shows every picture in a folder named `images/`, at any depth inside this folder. Each topic is a folder of its own, with its pictures in `images/` and its name in `name.txt`:

    data/
    └── biology/
        └── animals/
            ├── birds/          blue_tit, chicken, duck, ...
            ├── fish/           jellyfish, octopus
            ├── insects/        ant, bee, ...
            ├── mammals/
            │   ├── fox/
            │   │   ├── name.txt
            │   │   └── images/
            │   │       ├── example-red-fox-in-grass.jpg
            │   │       └── example-red-fox-in-snow.jpg
            │   └── ...
            └── reptiles/       crocodile, snake, turtle

The repository holds 59 animal topics, each with its `name.txt`. Four of them come with example pictures: the fox, the elephant, the blue tit and the turtle.

## Add an animal

1. Make a folder for it in its group, such as `biology/animals/mammals/zebra/`.
2. Put its pictures in an `images/` folder inside it. Turtle-OS shows PNG, JPEG, BMP, TGA and GIF files.
3. Write its name in `name.txt`, one line per language: the language's code, a tab, then the name.

       EN	zebra
       NL	zebra

Turtle-OS lists the pictures when it starts, so it shows new ones from its next start. It writes the topic's name under each of its pictures, in the language its `language` param names.

Git keeps your own pictures out of the repository. It tracks only the `name.txt` files and the example pictures, whose names start with `example-`.

## The example pictures

Each example is from Wikimedia Commons, where its author released it under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/): free to use, change and share, with no attribution required. They are 1280 pixels wide.

| Picture | Author | Source |
|---|---|---|
| `birds/blue_tit/images/example-blue-tit-in-blossom.jpg` | Romzig | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Blaumeise_%28April_2026%29_1.jpg) |
| `birds/blue_tit/images/example-blue-tit-on-a-twig.jpg` | Romzig | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Blaumeise_%28November_2025%29.jpg) |
| `mammals/elephant/images/example-african-elephant.jpg` | Hobbyfotowiki | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:African_bush_elephant_%28Loxodonta_africana%29,_Masai_Mara.jpg) |
| `mammals/elephant/images/example-elephants-at-a-waterhole.jpg` | cocoparisienne | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Elephant_Herd_Of_Elephants_African_Bush_Elephant.jpg) |
| `mammals/fox/images/example-red-fox-in-grass.jpg` | Romzig | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Rotfuchs_%28Mai_2025%29_1.jpg) |
| `mammals/fox/images/example-red-fox-in-snow.jpg` | Peter Cooper Jr. | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Red_fox_in_yard,_Charlton_MA_2025-12-26.jpg) |
| `reptiles/turtle/images/example-green-turtle-on-sand.jpg` | Marius Burger | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Chelonia_mydas_183369043.jpg) |
| `reptiles/turtle/images/example-green-turtle-swimming.jpg` | Zygy | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Chelonia_mydas_176499106.jpg) |
