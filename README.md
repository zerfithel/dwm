# Zerfithel's dwm build

* dwm version: 6.8
* commit: ab7a3371496c1ac2c1b7c8d40851abb921bf9b98

## Screenshots

![Neovim](showcase/nvim-c.png)
![Xresources](showcase/nvim-xresources.png)
![Terminals](showcase/terminals.png)

## Installation

```bash
git clone https://github.com/zerfithel/dwm
cd dwm
sudo make clean install
```

You can also apply my changes on top of stock dwm (ab7a3371496c1ac2c1b7c8d40851abb921bf9b98):

```bash
git switch master
git reset --hard ab7a3371496c1ac2c1b7c8d40851abb921bf9b98
git remote add zerfithel https://github.com/zerfithel/dwm
git fetch zerfithel
git switch -c zerfithel-custom --track zerfithel/custom
git rebase master
# resolve any conflicts
git switch master
```

## Patches

* actualfullscreen
* pertag_without_bar
* autostart
* moveresize
* movestack
* uselessgap
* xresources
* fixborders
