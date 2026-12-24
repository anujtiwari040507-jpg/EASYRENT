# Deploy EasyRent from GitHub to Render

**No VS Code or terminal is needed for these steps.** This is a single-instance, educational public demonstration of your full EasyRent application: HTML/CSS/JS, Node.js 24 REST transport, original compiled C++17 objects, SQLite database, renter/owner dashboards, and administrator dashboard.

## Before you begin

- You need a GitHub account and a Render account.
- Extract the ZIP with Windows File Explorer. Open the folder named `EasyRent`.
- Keep the GitHub repository private if you do not want to publish the original source/design documents. Authorized Render access to a private repository does not make the source public.
- **Use fictional test data and no real payment details.** The current project is not hardened for production customers.
- Start with a new database. Your previous local database or private ChatGPT site is not uploaded, overwritten or synchronized.

## A. Upload to GitHub

1. Go to <https://github.com/new> and sign in.
2. Set repository name to `EasyRent` (or another unique name). Select **Private**. Create the repository.
3. In an empty repository, choose the link to upload an existing file. In a repository with files, choose **Add file → Upload files**.
4. In File Explorer, open the extracted `EasyRent` directory and drag **its contents** (not the ZIP and not the outer folder) onto the upload page. Keep the directory structure.
5. Scroll down, enter a commit message such as `Add EasyRent website and Render deployment`, and commit to the `main` branch.
6. Verify the repository's top level contains these files and folders (the rest can be uploaded too):

   ```text
   EasyRent/
   ├── Dockerfile
   ├── render.yaml
   ├── package.json
   ├── README.md
   ├── DEPLOY_ON_RENDER.md
   ├── cpp/
   │   ├── domain_bridge.cpp
   │   └── original/
   ├── drizzle/
   ├── scripts/
   ├── web/
   └── worker/
   ```

   The dot-prefixed files `.gitignore`, `.dockerignore` and optional `.github/workflows/ci.yml` are included; verify them if your browser/file explorer skips them. The included `.openai` manifest and `.vscode` folder are optional for this deployment. If an upload misses a folder, upload that folder's contents to its corresponding repository path; you can also use **Add file → Create new file** with a path for a small missing file. Do not upload secret passwords, `.env` files, local database files or compiled binaries. GitHub offers a directory upload limit of 100 files per upload and 25 MiB per file through its web interface; this project's source package fits below those limits.

## B. Deploy on Render (recommended: using the supplied Blueprint)

1. Visit <https://dashboard.render.com/>. Sign up/sign in with GitHub, then grant Render access to the EasyRent repository.
2. Choose **New → Blueprint**. Connect the repository containing `render.yaml`. If you do not see it, check the GitHub app's repository access permissions.
3. Select your `main` branch. Keep the default `render.yaml` path. Review the service. It should be a Docker web service on the free plan.
4. When Render asks for `EASYRENT_ADMIN_PASSWORD`, generate a unique random password of at least **20 characters** with a password manager. Keep it privately saved; do not enter it in GitHub, a commit, the YAML file or any chat. Do not reuse a personal account password.
5. Apply/deploy the Blueprint. Wait for the logs to show a successful build and healthy service. The Dockerfile installs a compiler in a build stage, compiles the original C++ modules, packs the web assets and starts the native application.
6. Open the public URL displayed by Render. It will look like `https://easyrent-xxxx.onrender.com` (your actual address may differ).

You do not need to buy a domain. Render provides the service URL and handles HTTPS.

## C. Alternative: create a Web Service manually (if Blueprint is not available)

In Render, select **New → Web Service**, connect your GitHub repository, then use:

| Setting | Value |
|---|---|
| Name | easyrent (or easyrent-yourname) |
| Branch | main |
| Runtime / Language | Docker |
| Root Directory | Leave blank if Dockerfile is at repo root |
| Dockerfile Path | ./Dockerfile |
| Docker Build Context | . |
| Instance Type | Free |
| Health Check Path | /healthz |
| Auto-Deploy | On commit (default) |

Set these environment variables in Render's service settings before deployment:

| Name | Value |
|---|---|
| EASYRENT_PUBLIC_MODE | 1 |
| EASYRENT_BIND_HOST | 0.0.0.0 |
| EASYRENT_DB_PATH | /app/data/easyrent.sqlite |
| EASYRENT_DEMO_ACCOUNTS | 0 |
| EASYRENT_ADMIN_PASSWORD | Your own randomly generated 20+ character password |

Render automatically supplies `PORT` and `RENDER_EXTERNAL_URL`. Leave `EASYRENT_API_TOKEN` unset; standalone public mode is not the legacy token-gated API proxy. Leave `EASYRENT_PUBLIC_ORIGIN` unset when using the default Render URL. Do not set `localhost` as a public origin.

Click **Deploy Web Service**. If the health-check path setting is on the service settings page instead of the creation form, set it there after creation.

## D. Verify it works

Open the real service URL, then add these paths to the end:

| Address | Expected result |
|---|---|
| `/healthz` | `{"ok":true,"engine":"cpp17"}` |
| `/api/system` | `engine: "native-cpp"`, `cppConnected: true`, `publicMode: true` |
| `/api/listings` | A JSON array of current listings (initially empty) |
| `/api/admin/overview` (while signed out) | HTTP 401, not admin data |

The service's home page is the rental marketplace. The public catalog starts empty by design because the original seed accounts are shared, not real owners.

### Full demo workflow (test data only)

Use two different test accounts and preferably two separate browser profiles or a regular and private window.

1. Open the homepage → **List equipment** → register as an Owner with fictional test information. Add an example item (e.g. Test Camera, ₹450/day, quantity 2, pickup location Test Campus).
2. In a separate browser profile, register as a Renter. Find the item and request a rental with future dates.
3. Back in the owner account, approve the booking under Owner dashboard.
4. Return to the renter account, simulate payment and view the C++ generated receipt.
5. Submit a fictional rental issue.
6. Open the website footer → **Administrator access**. Enter the admin password you set in Render. The admin dashboard has Overview, Users, Equipment, Bookings, Disputes, and Audit log. Test resolving the issue and moderating a listing.
7. Log out of administrator access when finished.

The UI footer identifies the native C++ backend and simulated payments. New accounts, listing creation, booking, payment, moderation and dispute resolution invoke the compiled C++ domain adapter.

### Optional: enable shared sample accounts for a classroom showcase

The original three sample listings are seeded in SQLite, but are hidden along with passwordless sample login by default on Render. If you intentionally want them for a fictional classroom demo, change `EASYRENT_DEMO_ACCOUNTS` to `1` in Render and redeploy. If using Blueprint, also change the nonsecret value in `render.yaml` to keep configuration in sync.

**Shared demo visitors can see/change each other's sample bookings and listings. Never put personal details in a shared account.** Registered accounts cannot rent sample listings, and sample accounts cannot rent registered owners' listings in public mode. Set the switch back to `0` after the demo. The free instance may reset its database on redeployment.

## E. Free plan and persistent database

- The free service may go to sleep after 15 minutes with no traffic. A first visit can take approximately a minute while it wakes up.
- Its local filesystem is ephemeral. The included SQLite database persists across ordinary process restarts *on the same filesystem*, but can reset when Render restarts/replaces/redeploys the instance or spins it down. Seed data is recreated automatically. It is **not durable storage** on a free Render instance.
- For a durable pilot, upgrade the web service to a paid plan supporting disks and attach a persistent disk at `/app/data`, then ensure it is writable by the container's nonroot `node` user. Keep `EASYRENT_DB_PATH=/app/data/easyrent.sqlite` and a single instance. If using Blueprint, change its plan and add a disk configuration consistent with Render's current specification so a future sync doesn't revert the settings. Attaching a disk does not recover data from an earlier ephemeral instance. Back up the database before changing storage and schedule backups (SQLite's consistent backup API or equivalent; don't copy a live WAL database blindly).
- Real clients and real payments need additional work: verified identities and account recovery, production edge rate limits, authorization/security review, backups, data protection, proper payment integration, return/stock restoration, abuse moderation and monitoring. Paid plan alone is not production readiness.

## F. Update the website later

On GitHub, edit a file (or upload a replacement using **Add file → Upload files**), then commit to the linked branch. Render normally detects commits and redeploys. If it does not, open Render → your service → **Manual Deploy → Deploy latest commit**. The optional GitHub Actions workflow checks the native backend and Docker build on pushes/PRs; Docker/Render deployment itself does not depend on Actions.

## G. Common errors

| Error | What to check |
|---|---|
| Dockerfile not found | Dockerfile and render.yaml must be at the repository root, not in a nested ZIP folder. Filename is exactly Dockerfile, with no .txt suffix. |
| C++ compiler/source error | Make sure `cpp/domain_bridge.cpp` and every original header/source under `cpp/original` were uploaded. Check the build log. |
| Admin password/public origin configuration error | Render env must contain a private 20+ character password and public mode 1; use the default Render HTTPS URL; remove a legacy gateway token. |
| No open ports detected | Use Docker runtime, bind host 0.0.0.0 and Render's PORT. Do not override the Docker CMD. |
| Invalid origin (403) | Use the exact Render HTTPS URL (not a proxy/custom domain or localhost). A custom domain requires setting EASYRENT_PUBLIC_ORIGIN to its HTTPS origin and using that address consistently. |
| Too many requests (429) | Wait for Retry-After; the demo includes basic per-process limits. They are not a production rate limiter. |
| Empty marketplace | Expected for a fresh safe public instance. Register an owner and add equipment, or intentionally enable shared samples for a classroom test. |
| Lost bookings on the free plan | Ephemeral storage is expected. For durable data use a supported paid persistent disk and backups. |
| Forgot admin password | In Render, update EASYRENT_ADMIN_PASSWORD to a new private 20+ character password and redeploy. Public admin sessions are cleared on restart. |
| Website shows hosted demo instead of native C++ | Check /api/system on the Render URL (not the separate ChatGPT Site). A successful Render build must return native-cpp. |

## References

- GitHub repository creation: <https://docs.github.com/en/repositories/creating-and-managing-repositories/creating-a-new-repository>
- Render Docker: <https://render.com/docs/docker>
- Render web services: <https://render.com/docs/web-services>
- Render Blueprints: <https://render.com/docs/blueprint-spec>
- Render environment variables: <https://render.com/docs/environment-variables>
- Free plan limitations: <https://render.com/docs/free>
- Persistent disks: <https://render.com/docs/disks>

## Verification performed on this package

Compiled original C++17 class modules with GCC; ran all native REST, hosted-mode, admin, SQLite and public-origin tests with Node.js 24. The public-mode tests model Render's HTTPS proxy using a configured HTTPS origin and internal HTTP transport, and confirm Secure/HttpOnly cookies, origin enforcement, authorization, simulated payments, demo isolation and restart behavior. A browser smoke test could not run because the Chromium executable was unavailable. Docker CLI was also unavailable in the build environment, so the actual container image and live Render deployment still need to be verified (the optional CI workflow includes container build and smoke test). No public GitHub repository, Render service, or live URL was created for you.
