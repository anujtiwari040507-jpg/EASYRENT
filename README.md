# EasyRent — C++ OOP REST website

## Deploy from GitHub to Render (no terminal needed)

This version includes a Dockerfile and Render Blueprint. **Follow [DEPLOY_ON_RENDER.md](DEPLOY_ON_RENDER.md)** to upload the project with your browser, connect your GitHub repository, configure your private admin password, deploy, and verify the C++ engine. The native Render service hosts the website and REST endpoints together; HTTPS terminates at Render's proxy. No API gateway token is needed in this public mode.

Public deployments start with shared sample accounts disabled and an empty public catalog. Add equipment through a registered owner account, register a separate renter, and use fictional data to exercise the full workflow. Payments are simulated. The free instance uses ephemeral storage and can lose records; a paid persistent disk plus additional security/operations work is needed for a durable pilot.

This project adds a web marketplace and administrator dashboard to the supplied EasyRent C++17 course project. It has two clearly identified execution modes:

- **Native C++ mode (recommended for your project demonstration):** the browser makes real HTTP REST requests to a Node.js transport server on your machine. The server invokes a compiled C++17 domain adapter and persists records in SQLite. The exact original C++ headers and source modules are in `cpp/original/`. They are compiled unchanged. No real money is collected.
- **Hosted demo mode:** the existing private website uses its original Worker/D1 web implementation, now with the administrator dashboard. Cloudflare's Worker host cannot spawn a native C++ process. It uses an HTTP API proxy only when a separate, configured, reachable HTTPS native server is provided. The UI identifies the active engine; it does not claim a native connection while running the hosted demo. The two databases are separate.

## Run locally (Windows / VS Code)

1. Install Node.js 24 (includes the `node:sqlite` module) and a C++17 compiler. If using MSYS2 UCRT64, install the `mingw-w64-ucrt-x86_64-gcc` package and add `C:\msys64\ucrt64\bin` to PATH. Restart VS Code after updating PATH. The compiler command is `g++`; use `CXX` if your compiler executable is named differently. On Linux/macOS, use a compatible C++17 compiler (e.g. GCC, or a compiler set through CXX).
2. Extract the ZIP and open the `EasyRent` folder in VS Code. Open **Terminal > New Terminal**. Verify `node --version`, `npm --version`, and `g++ --version`.
3. Run `npm run start:cpp`. No third-party npm dependencies are required. This compiles the original classes and creates the web assets automatically.
4. Open `http://localhost:3000/` in your browser. The server must remain running in your terminal. Stop by pressing Ctrl+C. A local persistent SQLite database is created under `data/`; the original console data is unchanged. The terminal prints a randomly generated temporary administrator passcode if none was configured.
5. Click “Administrator access” in the website footer or “Administrator sign in” in the login modal and enter the passcode shown in the terminal. To use a fixed local password, set `EASYRENT_ADMIN_PASSWORD` to a private passcode of at least 12 characters before starting the process. Do not commit credentials. The original console program's sample admin password is not used by the website.
6. For a project demonstration, click Log in → Demo renter, create a booking for the cameras/laptop/bike, switch to the corresponding demo owner and approve it, switch back to the renter, simulate payment, and view the original C++-generated receipt. Report a booking issue and log in as administrator to resolve it. Admin moderation hides a listing, and only an administrator can reactivate a moderated listing. All demo payments and dispute settlements are records only, not real transfers or refunds.

You can also use **Terminal > Run Task > EasyRent: Run C++ REST Website** in VS Code. The terminal task runs until stopped. To test, run `npm run test:cpp`. It uses an isolated temporary database and checks HTTP, authorization, native C++ receipt generation, stock, disputes, moderation, audit and persistence. `npm test` exercises the hosted fallback and owner-based admin authentication with fixtures. Tests do not use or change your live site data.

## How your original C++ code is used

```text
Browser (HTML/CSS/JavaScript)
     |  JSON over HTTP (REST; /api/...)
     v
Node.js HTTP transport + authenticated routes (worker/index.js)
     |  typed commands over subprocess stdin/stdout (no shell invocation)
     v
cpp/domain_bridge.cpp -> compiled core.cpp, users.cpp, rentals.cpp, payments.cpp
     |  native objects/values: Price, Item, RentalListing, RentalRequest,
     |  Owner, Renter, Administrator, Payment, MockPaymentGateway, PaymentReceipt
     v
HTTP route persists the returned result in SQLite (local) / D1 (hosted demo).
```

`application.cpp` and `main.cpp` in `cpp/original/` retain the original interactive terminal and viva demonstrations. They are not linked into the REST adapter because their workflows use blocking terminal input. The API reuses the underlying class methods instead of automating the console. The separate REST server enforces authenticated roles, validates input, uses password hashes rather than the original plaintext demonstration login, and atomically updates inventory/booking state with a database trigger. The C++ process handles the original in-memory class operations and returns a structured result; the database is the durable source of record. The native adapter does not execute a real card or UPI payment; it invokes `MockPaymentGateway` with the selected simulated method.

## REST endpoint summary

| Method and path | Access | Purpose |
|---|---|---|
| GET `/api/system` | Public | Identify C++ native vs hosted demo mode and admin sign-in type |
| GET `/api/listings` | Public | Browse active listings |
| POST `/api/register`, `/api/login`, `/api/demo`, `/api/logout` | App accounts | Registration and authentication; cookies |
| GET `/api/session` | Session | Current signed-in account |
| GET `/api/mine` | Owner / renter | Personal listing and booking dashboard |
| POST `/api/listings` | Owner | Native listing creation |
| PATCH `/api/listings/:id` | Listing owner | Daily-rate and visibility update |
| POST `/api/bookings` | Renter | Native `RentalRequest` creation, duration and total |
| PATCH `/api/bookings/:id` | Authorized owner / renter | Approve, reject, cancel or simulate payment |
| GET / POST `/api/disputes` | Authorized booking participant | View own reported issues / submit issue |
| POST `/api/admin/login` | Verified site owner or local administrator passcode | Administrator session |
| GET `/api/admin/overview` | Admin | System counts, users, inventory, bookings, disputes, audit history |
| PATCH `/api/admin/listings/:id` | Admin | Moderate or reactivate with required reason |
| PATCH `/api/admin/disputes/:id` | Admin | Record resolution and create audit entry |

Example after logging in as a renter with a cookie-aware REST client: POST `/api/bookings` with JSON `{ "listingId": "LST-001", "start": "YYYY-MM-DD", "end": "YYYY-MM-DD" }`; use current/future dates. The return date is exclusive. POST and PATCH requests send `Content-Type: application/json`. Browser UI performs session handling automatically.

## Legacy hosted Site gateway (optional; separate from Render standalone mode)

The hosted Site is private for owner review. It does not run the native binary and does not share the local SQLite database. A separate always-on C++ capable host with HTTPS is required to switch the hosted site to native mode.

For a controlled deployment, start the native server behind your HTTPS reverse proxy and configure `EASYRENT_BIND_HOST`, `EASYRENT_PUBLIC_ORIGIN` (the hosted website's origin), a strong `EASYRENT_ADMIN_PASSWORD`, and a random gateway secret `EASYRENT_API_TOKEN` of at least 32 characters. Do not expose the process directly to the internet; keep it protected by a trusted TLS proxy, authentication, network access controls, rate limiting and backups. The hosting Site must receive the matching secret via its server-only environment configuration and `EASYRENT_CPP_API_URL` set to your HTTPS API origin; no credential belongs in client code. In connected mode the Site proxies API requests to the native API and fails clearly if it is unreachable. Do not point the hosted site at `localhost` or a temporary development server. Deploy and verify `/api/system` reports `native-cpp` before directing real clients to it. This gateway arrangement is separate from the included standalone Render deployment. Data migration between environments is not supplied.

For production, add a real payment provider, verified account recovery, rate limits, secure rental return and stock-restoration workflows, notifications, operational monitoring and a deployment/security review. Inventory follows the original project model (a paid rental permanently decrements the available quantity until stock management is extended). This is an educational implementation, not production-ready payment software.
