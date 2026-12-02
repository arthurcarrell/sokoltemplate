# Sokol Template Project
Template that includes a barebones working implementation of sokol_app and sokol_gfx held together with sokol_glue<br>
Sokol shdc for macos arm64 (non intel chips) also included for cross-platform shaders

Currently gives you the starter triangle.<br>
This is very much setup for MacOS use.

## Use as a template
run in a parent directory:
```
git clone https://github.com/arthurcarrell/sokoltemplate.git project-name
cd project-name
rm -rf .git
git init
```

## Why Sokol?
1. I vibe with its style, its snake_case and sets up the bare minimum boilerplate stuff for me
2. It allows me to write platform-independent shaders which it then compiles into C header files with type inference which is music to my ears

## Future Changes
I may make future changes to this project depending on what I think needs changing.
I might make a change where there's a bash file you can run to generate the impl and get the correct
sokol-shdc copy, to make it properly platform-agnostic. But I also might not. 

I havent actually made a project with Sokol yet, ive only set up the template, so there could be a lot
of changes.