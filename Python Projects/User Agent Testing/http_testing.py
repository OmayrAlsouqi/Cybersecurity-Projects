import argparse
import requests

def fetch_page(
    url: str,
    user_agent: str | None = None,
    proxy: str | None = None,
    timeout: float = 10.0,
):
    # Fetch a URL using requests with optional custom User-Agent and proxy settings.
    headers = {"User-Agent": user_agent} if user_agent else None
    proxies = {"http": proxy, "https": proxy} if proxy else None

    try:
        response = requests.get(
            url,
            headers=headers,
            proxies=proxies,
            timeout=timeout,
        )
        response.raise_for_status()
    except requests.exceptions.RequestException as exc:
        raise RuntimeError(f"Failed to fetch {url}: {exc}") from exc

    return response.text

def main():
    parser = argparse.ArgumentParser(
        description="Inspect HTTP responses with optional custom User-Agent and proxy settings using requests."
    )
    parser.add_argument(
        "url",
        help="Target URL to fetch (e.g., https://httpbin.org/ip)",
    )
    parser.add_argument(
        "-u",
        "--user-agent",
        help="Custom User-Agent header string",
    )
    parser.add_argument(
        "-p",
        "--proxy",
        help="HTTP/HTTPS proxy URL (e.g., http://127.0.0.1:8080)",
    )
    parser.add_argument(
        "-t",
        "--timeout",
        type=float,
        default=10.0,
        help="Request timeout in seconds (default: 10.0)",
    )

    args = parser.parse_args()

    try:
        content = fetch_page(
            url=args.url,
            user_agent=args.user_agent,
            proxy=args.proxy,
            timeout=args.timeout,
        )
    except RuntimeError as exc:
        raise SystemExit(f"Error: {exc}") from exc

    print(content)

if __name__ == "__main__":
    main()
