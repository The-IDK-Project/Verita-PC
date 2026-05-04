use serde::{Deserialize, Serialize};
use serde_json;
use rand::Rng;

#[cxx::bridge]
mod ffi {
    extern "Rust" {
        fn login(homeserver: &str, username: &str, password: &str) -> String;
        fn send_message(homeserver: &str, access_token: &str, room_id: &str, message: &str) -> String;
        fn get_joined_rooms(homeserver: &str, access_token: &str) -> String;
        fn get_room_messages(homeserver: &str, access_token: &str, room_id: &str, limit: u32) -> String;
    }
}

// --- Structs for API responses ---
#[derive(Serialize)] struct LoginRequest<'a> { r#type: &'a str, identifier: Identifier<'a>, password: &'a str }
#[derive(Serialize)] struct Identifier<'a> { r#type: &'a str, user: &'a str }
#[derive(Serialize, Deserialize)] struct LoginResponse { access_token: String, device_id: String, home_server: String, user_id: String }
#[derive(Serialize)] struct MessageEventBody<'a> { msgtype: &'a str, body: &'a str }
#[derive(Serialize, Deserialize)] struct JoinedRoomsResponse { joined_rooms: Vec<String> }
#[derive(Serialize, Deserialize)] struct RoomMessagesResponse { chunk: Vec<serde_json::Value> }


// --- API Functions ---

pub fn login(homeserver: &str, username: &str, password: &str) -> String {
    #[tokio::main]
    async fn login_async(homeserver: &str, username: &str, password: &str) -> Result<String, String> {
        let client = reqwest::Client::new();
        let url = format!("{}/_matrix/client/r0/login", homeserver);
        let request_body = LoginRequest { r#type: "m.login.password", identifier: Identifier { r#type: "m.id.user", user: username }, password };
        let response = client.post(&url).json(&request_body).send().await.map_err(|e| e.to_string())?;
        if response.status().is_success() {
            let login_response: LoginResponse = response.json().await.map_err(|e| e.to_string())?;
            serde_json::to_string(&login_response).map_err(|e| e.to_string())
        } else { Err(format!("Error: {}", response.status())) }
    }
    match login_async(homeserver, username, password) {
        Ok(response_json) => response_json,
        Err(e) => format!("{{\"error\":\"{}\"}}", e),
    }
}

pub fn send_message(homeserver: &str, access_token: &str, room_id: &str, message: &str) -> String {
    #[tokio::main]
    async fn send_message_async(homeserver: &str, access_token: &str, room_id: &str, message: &str) -> Result<String, String> {
        let client = reqwest::Client::new();
        let txn_id: String = rand::thread_rng().sample_iter(&rand::distributions::Alphanumeric).take(16).map(char::from).collect();
        let url = format!("{}/_matrix/client/r0/rooms/{}/send/m.room.message/{}?access_token={}", homeserver, room_id, txn_id, access_token);
        let request_body = MessageEventBody { msgtype: "m.text", body: message };
        let response = client.put(&url).json(&request_body).send().await.map_err(|e| e.to_string())?;
        if response.status().is_success() { Ok("{}".to_string()) } else { Err(format!("Error: {}", response.status())) }
    }
    match send_message_async(homeserver, access_token, room_id, message) {
        Ok(response) => response,
        Err(e) => format!("{{\"error\":\"{}\"}}", e),
    }
}

pub fn get_joined_rooms(homeserver: &str, access_token: &str) -> String {
    #[tokio::main]
    async fn get_joined_rooms_async(homeserver: &str, access_token: &str) -> Result<String, String> {
        let client = reqwest::Client::new();
        let url = format!("{}/_matrix/client/r0/joined_rooms?access_token={}", homeserver, access_token);
        let response = client.get(&url).send().await.map_err(|e| e.to_string())?;
        if response.status().is_success() {
            let rooms_response: JoinedRoomsResponse = response.json().await.map_err(|e| e.to_string())?;
            serde_json::to_string(&rooms_response).map_err(|e| e.to_string())
        } else { Err(format!("Error: {}", response.status())) }
    }
    match get_joined_rooms_async(homeserver, access_token) {
        Ok(response) => response,
        Err(e) => format!("{{\"error\":\"{}\"}}", e),
    }
}

pub fn get_room_messages(homeserver: &str, access_token: &str, room_id: &str, limit: u32) -> String {
    #[tokio::main]
    async fn get_room_messages_async(homeserver: &str, access_token: &str, room_id: &str, limit: u32) -> Result<String, String> {
        let client = reqwest::Client::new();
        let url = format!("{}/_matrix/client/r0/rooms/{}/messages?dir=b&limit={}&access_token={}", homeserver, room_id, limit, access_token);
        let response = client.get(&url).send().await.map_err(|e| e.to_string())?;
        if response.status().is_success() {
            let text = response.text().await.map_err(|e| e.to_string())?;
            Ok(text)
        } else {
            Err(format!("Error: {}", response.status()))
        }
    }
    match get_room_messages_async(homeserver, access_token, room_id, limit) {
        Ok(response) => response,
        Err(e) => format!("{{\"error\":\"{}\"}}", e),
    }
}
