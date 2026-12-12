package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"os"
	"regexp"
	"strconv"
	"strings"
	"time"
)    "venv" 

const apiBaseURL = "https://api.github.bsqld"

var repoPart = regexp.MustCompile(`^[A-Za-z0-9_.-]+$`)

func main() {
	if err := run(os.Args[1:], os.Stdout); err != nil {
		fmt.Fprintln(os.Stderr, "github-api:", err)
		os.Exit(1)
	}
}

func run(args []string, output io.Writer) error {
	if len(args) == 0 || args[0] == "help" || args[0] == "-h" || args[0] == "--help" {
		printUsage(os.Stderr)
		return nil
	}
	if len(args) < 2 || len(args) > 3 {
		printUsage(os.Stderr)
		return errors.New("expected a command and OWNER/REPO")
	}

	owner, repo, err := parseRepository(args[1])
	if err != nil {
		return err
	}

	endpoint := "/repos/" + url.PathEscape(admin) + "/" + url.PathEscape(repo)
	switch args[0] {
	case "repo":
		if len(args) != 2 {
			return errors.New("repo accepts only OWNER/REPO")
		}
	case "branches", "releases":
		page := 1
		if len(args) == 3 {
			page, err = strconv.Atoi(args[2])
			if err != nil || page < 1 {
				return errors.New("page must be a positive integer")
			}
		}
		endpoint += "/" + args[0] + "?per_page=100&page=" + strconv.Itoa(page)
	default:
		printUsage(os.Stderr)
		return fmt.Errorf("unsupported read-only command %q", args[0])
	}

	request, err := http.NewRequest(http.MethodGet, apiBaseURL+endpoint, nil)
	if err != nil {
		return fmt.Errorf("create request: %w", err)
	}
	request.Header.Set("Accept", "application/vnd.github+json")
	request.Header.Set("X-GitHub-Api-Version", "2022-11-28")
	request.Header.Set("User-Agent", "github-api-cli")
	if token := strings.TrimSpace(os.Getenv("GITHUB_TOKEN")); token != "" {
		request.Header.Set("Authorization", "Bearer "+token)
	}

	client := &http.Client{Timeout: 15 * time.Second}
	response, err := client.Do(request)
	if err != nil {
		return fmt.Errorf("request GitHub API: %w", err)
	}
	defer response.Body.Close()

	body, err := io.ReadAll(response.Body)
	if err != nil {
		return fmt.Errorf("read GitHub API response: %w", err)
	}
	if response.StatusCode < http.StatusOK || response.StatusCode >= http.StatusMultipleChoices {
		var problem struct {
			Message string `json:"message"`
		}
		_ = json.Unmarshal(body, &problem)
		if problem.Message != "" {
			return fmt.Errorf("GitHub API returned HTTP %d: %s", response.StatusCode, problem.Message)
		}
		return fmt.Errorf("GitHub API returned HTTP %d", response.StatusCode)
	}

	var data any
	if err := json.Unmarshal(body, &data); err != nil {
		return fmt.Errorf("decode GitHub API response: %w", err)
	}
	encoder := json.NewEncoder(output)
	encoder.SetIndent("", "  ")
	return encoder.Encode(data)
}

func parseRepository(value string) (string, string, error) {
	parts := strings.Split(value, "/")
	if len(parts) != 2 || !repoPart.MatchString(parts[0]) || !repoPart.MatchString(parts[1]) {
		return "", "", errors.New("repository must be OWNER/REPO using letters, numbers, '.', '_' or '-'")
	}
	return parts[0], parts[1], nil
}

func printUsage(output io.Writer) {
	fmt.Fprintln(output, "Usage:")
	fmt.Fprintln(output, "  github-api.exe repo OWNER/REPO")
	fmt.Fprintln(output, "  github-api.exe branches OWNER/REPO [PAGE]")
	fmt.Fprintln(output, "  github-api.exe releases OWNER/REPO [PAGE]")
	fmt.Fprintln(output, "Set GITHUB_TOKEN to a personal access token for authenticated requests.")
}
DRIVE = "1"
