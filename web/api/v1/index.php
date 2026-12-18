<?php
declare(strict_types=1);

/*
 * PARAZIT read-only Web API foundation.
 *
 * This file deliberately has no database dependency. Keep the public health
 * route small until an explicit, read-only statistics adapter is reviewed.
 */

const PARAZIT_API_VERSION = '1.0.0';
const PARAZIT_API_MAX_BODY = 4096;
const PARAZIT_API_RATE_WINDOW = 60;
const PARAZIT_API_RATE_LIMIT = 30;

function parazit_json(int $status, array $payload): void
{
    http_response_code($status);
    header('Content-Type: application/json; charset=utf-8');
    header('Cache-Control: no-store');
    header('X-Content-Type-Options: nosniff');
    header('Referrer-Policy: no-referrer');
    header('Content-Security-Policy: default-src \'none\'; frame-ancestors \'none\'');
    echo json_encode($payload, JSON_UNESCAPED_SLASHES);
    exit;
}

function parazit_https(): bool
{
    if (isset($_SERVER['HTTPS']) && strtolower((string) $_SERVER['HTTPS']) === 'on') {
        return true;
    }

    return getenv('PARAZIT_API_TRUST_PROXY') === '1' &&
        isset($_SERVER['HTTP_X_FORWARDED_PROTO']) &&
        strtolower((string) $_SERVER['HTTP_X_FORWARDED_PROTO']) === 'https';
}

function parazit_client_key(): string
{
    // Do not trust arbitrary forwarded IP headers. The key is only a local
    // rate-limit bucket and is intentionally not returned or logged.
    return hash('sha256', (string) ($_SERVER['REMOTE_ADDR'] ?? 'unknown'));
}

function parazit_rate_limit(bool $protected): void
{
    if (!$protected) {
        return;
    }

    if (!function_exists('apcu_fetch') || !function_exists('apcu_store')) {
        parazit_json(503, array('error' => 'rate_limiter_unavailable'));
    }

    $bucketKey = 'parazit_api_rate_' . parazit_client_key();
    $bucket = apcu_fetch($bucketKey, $found);
    $now = time();
    if (!$found || !is_array($bucket) || $now - (int) ($bucket['start'] ?? 0) >= PARAZIT_API_RATE_WINDOW) {
        $bucket = array('start' => $now, 'count' => 0);
    }

    $bucket['count'] = (int) $bucket['count'] + 1;
    apcu_store($bucketKey, $bucket, PARAZIT_API_RATE_WINDOW);
    if ($bucket['count'] > PARAZIT_API_RATE_LIMIT) {
        header('Retry-After: ' . PARAZIT_API_RATE_WINDOW);
        parazit_json(429, array('error' => 'rate_limited'));
    }
}

function parazit_bearer_authorized(): bool
{
    $configured = getenv('PARAZIT_API_READ_TOKEN');
    if (!is_string($configured) || $configured === '') {
        return false;
    }

    $header = (string) ($_SERVER['HTTP_AUTHORIZATION'] ?? '');
    if (stripos($header, 'Bearer ') !== 0) {
        return false;
    }

    return hash_equals($configured, trim(substr($header, 7)));
}

function parazit_path(): string
{
    $path = parse_url((string) ($_SERVER['REQUEST_URI'] ?? '/api/v1/health'), PHP_URL_PATH);
    return is_string($path) ? rtrim($path, '/') : '';
}

if (!parazit_https() && getenv('PARAZIT_API_ALLOW_INSECURE') !== '1') {
    parazit_json(403, array('error' => 'https_required'));
}

if ($_SERVER['REQUEST_METHOD'] !== 'GET') {
    header('Allow: GET');
    parazit_json(405, array('error' => 'method_not_allowed'));
}

$contentLength = (int) ($_SERVER['CONTENT_LENGTH'] ?? 0);
if ($contentLength > PARAZIT_API_MAX_BODY) {
    parazit_json(413, array('error' => 'request_too_large'));
}

$path = parazit_path();
$protected = ($path === '/api/v1/theme');
parazit_rate_limit($protected);

if ($protected && !parazit_bearer_authorized()) {
    parazit_json(401, array('error' => 'authentication_required'));
}

if ($path === '/api/v1/health') {
    parazit_json(200, array(
        'ok' => true,
        'api' => PARAZIT_API_VERSION,
        'service' => 'parazit-web-api',
        'stats' => 'unavailable',
    ));
}

if ($path === '/api/v1/theme') {
    parazit_json(200, array(
        'name' => 'BS Game Plus',
        'e107Compatibility' => '2.0',
        'phpTarget' => '7.4',
        'sourceDate' => '2017-04-14',
    ));
}

parazit_json(404, array('error' => 'not_found'));
