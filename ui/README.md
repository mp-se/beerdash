# BeerDash User Interface

Web user interface for the BeerDash kegerator e-ink display (Waveshare ESP32-S3-ePaper-3.97). It is built with Vue 3 + Vite and embedded gzipped in the firmware (see `../html`).




## Recommended IDE Setup

[VSCode](https://code.visualstudio.com/) + [Volar](https://marketplace.visualstudio.com/items?itemName=Vue.volar) (and disable Vetur).

## Customize configuration

See [Vite Configuration Reference](https://vitejs.dev/config/).

## Project Setup

```sh
npm install
```

### Compile and Hot-Reload for Development

```sh
npm run dev
```

### Compile and Minify for Production

```sh
npm run build
```

### Run Unit Tests with [Vitest](https://vitest.dev/)

```sh
npm run test
```

### Lint with [ESLint](https://eslint.org/)

```sh
npm run lint
```

### Mock Server

```sh
npm run mock
```

## Development

Run these in separate terminal windows.

```
npm run mock
npm run dev
```

## Git commands


Add a new tag
```
git tag -a [tag_name] HEAD -m "Tag message"
git push origin tag [tag_name]
```


## Shared files

Views, fragments and modules that are common to all projects are copied from `../../gravitymon` by:

```
./copy_files.sh
```

Do not edit the copied files, adapt through the app specific modules in `src/modules` instead.

## Firmware integration

After `npm run build` copy `dist/assets/index.js.gz` to `../html/app.js.gz` and `dist/assets/style.css.gz` to `../html/app.css.gz` before building the firmware (the CI build in `.github/workflows/pio-build.yaml` does this).
