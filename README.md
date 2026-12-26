# teeldeer-c-client

A blazing-fast C client for [tldr](https://tldr.sh/) pages on Linux.

## Why?

I'm a Fedora user. At the time of writing this, Fedora 45 still hasn't received the official Rust client, and the Python one is **slow as hell**. So I wrote my own in C. It's tiny, it's fast, and it does exactly one thing: render tldr pages with pretty colors in your terminal.

## Features

- **Stupidly fast** — compared to the Python client, it's not even a contest
- **Colorized output** — headings in cyan, commands in green, placeholders in red
- **Zero dependencies** — just the C standard library
- **Single file** — the whole thing is one `main.c` you can read in 5 minutes

## Disclaimer

Read this before you use it:

- **Linux only**, and specifically targeted at **Debian and Red Hat family** distros
- I wrote this with **only my own system in mind** — I don't recommend using it as-is
- It's simple enough that you can (and should) tweak it for your setup. I'm an amateur, and nothing here is complex
- It's still **much faster than the Python client**
- I'm only using this until the Rust client lands in Fedora 45
- The code assumes tldr pages live in `linux/<command>.md` — see [Installation](#installation) below

## Installation

### 1. Clone the repo

```bash
git clone https://github.com/<your-username>/teeldeer-c-client.git
cd teeldeer-c-client
```

### 2. Compile

The client reads `linux/<command>.md` from an absolute path baked into the binary. **Before compiling**, open `main.c` and replace `USERNAME` in this line with your actual username:

```c
snprintf(file, sizeof(file), "/home/USERNAME/Projects/teeldeer-c-client/linux/%s.md", argv[1]);
```

So if your repo lives at `/home/your-user-name/Projects/teeldeer-c-client`, the line becomes:

```c
snprintf(file, sizeof(file), "/home/your-user-name/Projects/teeldeer-c-client/linux/%s.md", argv[1]);
```

Then compile:

```bash
gcc -O2 -Wall -Wextra -o tldr main.c
```

That's it. You now have a `tldr` binary in the repo directory.

> **Tip:** `-O2` matters here — it's what makes it fast.

### 3. Make it available everywhere

You have two options.

**Option A — Alias (simplest):**

Add this to your `~/.bashrc` (or `~/.zshrc`):

```bash
alias tldr='/path/to/teeldeer-c-client/tldr'
```

**Option B — Install to `/usr/local/bin`:**

```bash
sudo cp tldr /usr/local/bin/tldr
```

### 4. Reload your shell

```bash
source ~/.bashrc
```

## Usage

```bash
tldr <command>
```

Examples:

```bash
tldr ls
tldr grep
tldr tar
tldr curl
```

If a page doesn't exist, you'll get:

```
cannot open /home/<you>/Projects/teeldeer-c-client/linux/<command>.md
```

## How the coloring works

The parser understands the tldr markdown format:

| Markdown syntax | Rendered as |
|-----------------|-------------|
| `# heading`     | **Bold cyan** |
| `> description` | Plain text |
| `- description` | **Bold** |
| `` `command` `` | **Green** |
| `{{placeholder}}` | **Red** inside a command |

Example page:

```markdown
# tar

> Archiving utility.
> More information: <https://www.gnu.org/software/tar>.

- Extract an archive:

`tar xf {{path/to/archive.tar}}`
```

Renders with `# tar` in bold cyan, the description in bold, `tar xf` in green, and `path/to/archive.tar` in red.

## Project structure

```
teeldeer-c-client/
├── main.c        # the entire client
├── linux/        # tldr pages (already present)
│   ├── ls.md
│   ├── grep.md
│   ├── tar.md
│   └── ...
└── README.md
```

## Known limitations

- Only reads `linux/<command>.md` — no support for `common/` pages or other platforms
- No fuzzy search, no page listing, no `--update` — it renders one page and exits
- Markdown support is limited to the tldr subset described above
- The path to the `linux/` folder is hardcoded at compile time — you must edit `main.c` and recompile if you move the repo

## Credits

The `linux/` tldr pages used by this client are copied from the official [tldr-pages/tldr](https://github.com/tldr-pages/tldr) repository and are licensed under [CC-BY 4.0](https://creativecommons.org/licenses/by/4.0/). No changes were made to the page content. If you redistribute this repo with the `linux/` folder included, keep this attribution intact.

`main.c` is my own original code and is not subject to the tldr license.

## License

`main.c`: do whatever you want with it.

`linux/` pages: [CC-BY 4.0](https://creativecommons.org/licenses/by/4.0/) — see [Credits](#credits).
