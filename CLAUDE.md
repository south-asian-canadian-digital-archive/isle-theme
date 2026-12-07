# CLAUDE.md — sacda theme (isle-theme)

The Drupal 11 theme for the South Asian Canadian Digital Archive (SACDA) site.
It is a git submodule of the `isle` repo at
`drupal/rootfs/var/www/drupal/web/themes/custom/sacda`; the parent repo's CLAUDE.md
has the project-wide rules (config sync, deploys, never touch PROD). All theme work
goes here — `islandora_dxpr` is not used.

## Layout

| Path | What |
|---|---|
| `sacda.theme` + `includes/*.inc` | preprocess hooks (front page, breadcrumbs, Mirador, facets, embedded exhibit pages, team, carousel, theme settings) |
| `templates/` | Twig: `page/`, `node/`, `layout/` (regions incl. `media_content`, `filters`), `block/`, `facets/`, `navigation/`, `macros/` (hero, button, search) |
| `src/css/` | Tailwind v4; `main.css` is the entry, partials `_*.css` |
| `src/js/*.ts` | one bundle per file (search, filters panel, carousel, PDF preview, Mirador controls, …) |
| `viewers/` | React viewers: `images.jsx` (Mirador 4 + text overlay), `av.jsx` (Ramp), recognized-text search |
| `scripts/` | Bun build scripts; `scripts/seed/` seeds the supplement pages' content |
| `config/install` | default block placements and `sacda.settings` |
| `static/` | images and fonts used by templates and hero fallbacks |
| `prototypes/` | throwaway experiments, not shipped |

## Build

```bash
bun install --frozen-lockfile
bun run build     # Tailwind + one JS bundle per src/js file, viewers, then sacda.libraries.yml
bun run dev       # watch + livereload
```

- `dist/` is **gitignored**. The isle CI builds it into the Drupal image, so PROD never
  needs a local build; on DEV (theme bind-mounted) run `bun run build` yourself.
- `sacda.libraries.yml`'s `global` library is **generated** by
  `scripts/update-libraries.ts` from `dist/` — a new `src/js` file appears after a build.
  Keep the hand-written viewer libraries below it.
- After any template, preprocess, CSS or JS change: `drush cr` in the Drupal container.

## Conventions

- Styling with Tailwind v4 (and GSAP for motion). Add classes through Drupal's
  `attributes` object (`attributes.addClass(...)`), never by dropping `attributes`.
- Viewers are blocks in the `media_content` region with visibility conditions, not
  Islandora Contexts. See the parent CLAUDE.md for the conditions that work.
- Templates choose by archival level for archival_component nodes; the collection
  template is only for full Collection-level pages. `node--collection*.html.twig` are
  leftovers of the deleted legacy types.
- Embedded exhibit pages (`page--embedded-exhibit.html.twig`, `includes/embedded_exhibit.inc`)
  show only the exhibit: no page title or author line, full width.
- Work on a branch, merge to `main`, push, then bump the pointer in the parent repo.
  The parent's staging build takes this repo's `dev` branch, which must contain `main`.

## Gotchas

- Hero banners come from sacda_modules (`sacda_hero` config); their media are content.
  A hero with no image usually means a missing `image_fallback`, not a theme bug.
- Some front-page links and carousel defaults still point at the old `sacda.ca`
  site, and Font Awesome/Typekit load from CDNs (`page.html.twig`, `src/css/main.css`).
- `.agent/rules/` holds old notes from another editor; their Docker paths are out of date.
- `old_stuff/` (reference copy of the old CollectiveAccess front end) is gitignored.
- Never add AI attribution to commits.
